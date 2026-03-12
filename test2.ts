import { Inject, Injectable } from '@angular/core';
import { AppLoggerService } from 'src/app/hw-sim/utilities/app-logger/app-logger.service';
import { CapacitorHttp as Http } from '@capacitor/core';
import { AuthConfig } from 'src/app/hw-sim/features/login/config/auth-config';
import { AUTH_CONFIG } from 'src/app/hw-sim/features/login/auth/auth.tokens';
import { from, map, Observable, switchMap, throwError } from 'rxjs';
import { SecureStoragePluginCapacitorService } from 'src/app/hw-sim/core/secure-storage-plugin-capacitor/secure-storage-plugin-capacitor.service';
import { SecureStoragePluginCapacitorKeys } from 'src/app/hw-sim/data/enums/secure-storage-plugin-capacitor-keys';
import { PreferencesPluginCapacitorKeys } from 'src/app/hw-sim/data/enums/preferences-plugin-capacitor-keys';
import { PreferencesPluginCapacitorService } from 'src/app/hw-sim/core/preferences-plugin-capacitor/preferences-plugin-capacitor.service';

@Injectable({
  providedIn: 'root',
})
export class MobileTokenManager {
  constructor(
    private logger: AppLoggerService,
    private preferencesCapacitorService: PreferencesPluginCapacitorService,
    private secureStorageCapacitorPluginService: SecureStoragePluginCapacitorService,
    @Inject(AUTH_CONFIG) private config: AuthConfig,
  ) {}

  async getAccessToken(): Promise<string | null> {
    return this.secureStorageCapacitorPluginService.getItem(
      SecureStoragePluginCapacitorKeys.ACCESS_TOKEN,
    );
  }

  async getRefreshToken(): Promise<string | null> {
    return this.secureStorageCapacitorPluginService.getItem(
      SecureStoragePluginCapacitorKeys.REFRESH_TOKEN,
    );
  }

  async isTokenExpired(): Promise<boolean> {
    try {
      const value = await this.secureStorageCapacitorPluginService.getItem(
        SecureStoragePluginCapacitorKeys.ACCESS_TOKEN_EXPIRES_AT,
      );
      if (!value) return true;
      const expiresAt = parseInt(value, 10);
      return isNaN(expiresAt) || Date.now() >= expiresAt;
    } catch (error) {
      this.logger.exception(
        `[CapacitorTokenManager] Error checking token expiration.`, error);
      return true;
    }
  }

  async isAuthenticated(): Promise<boolean> {
    const token = await this.getAccessToken();
    return token !== null && !(await this.isTokenExpired());
  }

  async refreshAccessToken(): Promise<any> {
    const refreshToken = await this.getRefreshToken();
    if (!refreshToken) throw new Error('AUTH_ERROR_NO_REFRESH_TOKEN');

    const tokenUrl = `${this.config.domain}/oauth/token`;
    const body = new URLSearchParams({
      grant_type: 'refresh_token',
      client_id: this.config.clientId,
      refresh_token: refreshToken,
    });

    try {
      const response = await Http.request({
        method: 'POST',
        url: tokenUrl,
        data: body.toString(),
        headers: { 'Content-Type': 'application/x-www-form-urlencoded' },
      });

      if (!response || !response.data) {
        this.logger.error(
          `[CapacitorTokenManager] Invalid response structure: ${JSON.stringify(response)}`,
        );
        throw new Error('Invalid refresh token response structure');
      }

      if (!response.data.access_token) {
        this.logger.error(
          `[CapacitorTokenManager] No access_token in response: ${JSON.stringify(response.data)}`,
        );
        throw new Error('No access token in refresh token response');
      }
      const tokens = response.data;
      await this.storeTokens(tokens);
      return tokens;
    } catch (error) {
      this.logger.exception(
        `[CapacitorTokenManager] Error refreshing access token`, error);
      throw new Error('Failed to refresh access token');
    }
  }

  exchangeCodeForToken(code: string): Observable<any> {
    const tokenUrl = `${this.config.domain}oauth/token`;

    return from(
      this.preferencesCapacitorService.getItem(
        PreferencesPluginCapacitorKeys.PKCE_CODE_VERIFIER,
      ),
    ).pipe(
      switchMap((codeVerifier) => {
        if (!codeVerifier) {
          return throwError(() => new Error('PKCE code verifier missing'));
        }

        const body = new URLSearchParams({
          grant_type: 'authorization_code',
          client_id: this.config.clientId,
          code,
          redirect_uri: this.config.redirectUri,
          code_verifier: codeVerifier,
        });

        return from(
          Http.request({
            method: 'POST',
            url: tokenUrl,
            data: body.toString(),
            headers: {
              'Content-Type': 'application/x-www-form-urlencoded',
            },
          }),
        );
      }),
      map((response: any) => {
        if (!response?.data?.access_token) {
          throw new Error('Invalid token response');
        }

        this.storeTokens(response.data);
        return response.data;
      }),
    );
  }

  async storeTokens(tokens: any): Promise<void> {
    if (tokens.access_token) {
      await this.secureStorageCapacitorPluginService.setItem(
        SecureStoragePluginCapacitorKeys.ACCESS_TOKEN,
        tokens.access_token,
      );
    }
    if (tokens.refresh_token) {
      await this.secureStorageCapacitorPluginService.setItem(
        SecureStoragePluginCapacitorKeys.REFRESH_TOKEN,
        tokens.refresh_token,
      );
    }
    if (tokens.expires_in) {
      const expiresAt = Date.now() + tokens.expires_in * 1000 - 30000;
      await this.secureStorageCapacitorPluginService.setItem(
        SecureStoragePluginCapacitorKeys.ACCESS_TOKEN_EXPIRES_AT,
        expiresAt.toString(),
      );
    }
  }

  async clearTokens(): Promise<void> {
    this.secureStorageCapacitorPluginService.clear();
    this.preferencesCapacitorService.clear();

    // await Promise.all([
    //   this.secureStorageCapacitorPluginService.removeItem(
    //     SecureStoragePluginCapacitorKeys.ACCESS_TOKEN,
    //   ),
    //   this.secureStorageCapacitorPluginService.removeItem(
    //     SecureStoragePluginCapacitorKeys.REFRESH_TOKEN,
    //   ),
    //   this.secureStorageCapacitorPluginService.removeItem(
    //     SecureStoragePluginCapacitorKeys.ACCESS_TOKEN_EXPIRES_AT,
    //   ),
    //   this.preferencesCapacitorService.removeItem(
    //     PreferencesPluginCapacitorKeys.PKCE_CODE_VERIFIER,
    //   ),
    // ]);
  }
  async getValidAccessToken(): Promise<string | null> {
    try {
      const token = await this.secureStorageCapacitorPluginService.getItem(
        SecureStoragePluginCapacitorKeys.ACCESS_TOKEN,
      );
      if (!token) return null;
            console.log("Capacitor token:", token);
      const isTokenExpired = await this.isTokenExpired();
      console.log("Is token expired?", isTokenExpired);
      if (isTokenExpired) {
        this.logger.log('[AuthService] Token expired, auto-refreshing...');
        await this.refreshAccessToken();
        const newToken = await this.secureStorageCapacitorPluginService.getItem(
          SecureStoragePluginCapacitorKeys.ACCESS_TOKEN,
        );
        return newToken;
      }
      console.log(token);
      return token;
    } catch (error: any) {
      if (error?.message === 'AUTH_ERROR_NO_REFRESH_TOKEN') {
        this.logger.exception(
          '[CapacitorTokenManager] No refresh token available', error);
        await this.clearTokens();
        throw new Error('AUTH_ERROR_NO_REFRESH_TOKEN');
      }
      this.logger.exception(
        `[CapacitorTokenManager] Error getting valid access token`, error);
      throw new Error('Failed to get valid access token');
    }
  }
}
 