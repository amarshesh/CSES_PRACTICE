import {HttpClient, HttpHeaders} from '@angular/common/http';
import {Inject, Injectable, signal} from '@angular/core';
import {firstValueFrom, Subject} from 'rxjs';

import {App} from '@capacitor/app';
import {Browser} from '@capacitor/browser';
import {CapacitorHttp as Http} from '@capacitor/core';
import {LocalStorageService} from 'src/app/hw-sim/core/local-storage/local-storage.service';
import {PlatformTypeService} from 'src/app/hw-sim/core/platform-type/platform-type.service';
import {PreferencesPluginCapacitorService} from 'src/app/hw-sim/core/preferences-plugin-capacitor/preferences-plugin-capacitor.service';
import {LocalStorageKeys} from 'src/app/hw-sim/data/enums/local-storage-keys';
import {PlatformType} from 'src/app/hw-sim/data/enums/platform-type';
import {PreferencesPluginCapacitorKeys} from 'src/app/hw-sim/data/enums/preferences-plugin-capacitor-keys';
import {AppLoggerService} from 'src/app/hw-sim/utilities/app-logger/app-logger.service';
import {
  generateCodeChallenge,
  generateCodeVerifier,
} from '../../../utilities/token-generator/token-generator-utils';
import {AuthAdapter} from '../adapter/auth-adapter';
import {AuthConfig} from '../config/auth-config';
import {MobileTokenManager} from '../manager/mobile-token-manager';
import {WebTokenManager} from '../manager/web-token-manager';
import {AuthResponse} from './auth-response.type';
import {AUTH_ADAPTER, AUTH_CONFIG} from './auth.tokens';

@Injectable({ providedIn: 'root' })
export class AuthService {
  private authSuccess$ = new Subject<void>();
  authSuccessObservable$ = this.authSuccess$.asObservable();

  private authError$ = new Subject<string>();
  authErrorObservable$ = this.authError$.asObservable();

  private userLoggedOut$ = new Subject<void>();
  userLoggedOutObservable$ = this.userLoggedOut$.asObservable();

  private userInfo$ = new Subject<void>();
  userInfoObservable$ = this.userInfo$.asObservable();

  userInfoSignal = signal<any>(null);

  platformType!: PlatformType;

  constructor(
    private http: HttpClient,
    private readonly platformTypeService: PlatformTypeService,
    private readonly localStorageService: LocalStorageService,
    private readonly logger: AppLoggerService,
    private readonly preferencesCapacitorService: PreferencesPluginCapacitorService,
    @Inject(AUTH_ADAPTER) private adapter: AuthAdapter,
    @Inject(AUTH_CONFIG) private config: AuthConfig,
    @Inject(MobileTokenManager) private mobileTokenManager: MobileTokenManager,
    @Inject(WebTokenManager) private webTokenManager: WebTokenManager,
  ) {
    // expose to capacitor bridge
    (window as any).authService = this;
    this.platformType = this.platformTypeService.getPlatformType();

    this.initializeListeners();
  }

  initializeListeners() {
    if (this.platformType === PlatformType.Capacitor) {
      this.logger.log('[AuthService]-Capacitor platform detected');
      this.setupCapacitorListener();
    }
  }
  async logout(): Promise<void> {
    this.logger.log('[AuthService] logout() called');

    if(this.platformType === PlatformType.Electron) {
      const bridge = (window as any).electronAPI;

      this.logger.trace(`Electron bridge: ${bridge}`);

      if (!bridge || !bridge.logout) {
        this.logger.error(`Electron auth bridge not available`);
        return;
      }

      bridge.logout();
      return;
    }

    if(this.platformType === PlatformType.Web) {
      this.webTokenManager?.clearTokens();
    } else if (this.platformType === PlatformType.Capacitor) {
      await this.mobileTokenManager?.clearTokens();
    }

    const params = new URLSearchParams({
      client_id: this.config.clientId,
      returnTo: this.config.logoutRedirectUri,
    });

    const logoutUrl = `${this.config.domain}/logout?${params.toString()}`;

    this.logger.log('[AuthService] Logout URL built:');
    this.logger.trace(logoutUrl);

    await this.adapter.openAuthUrl(logoutUrl);
    //clear storage data
    // Wait for the user to log out
    this.userLoggedOut$.next();
    this.logger.log('[AuthService] User logged out successfully');
  }

  async login(): Promise<void> {
    if (this.platformType === PlatformType.Electron) {
      const bridge = (window as any).electronAPI;

      this.logger.trace(`Electron bridge: ${bridge}`);

      if (!bridge || !bridge.login) {
        this.logger.error(`Electron auth bridge not available`);
        return;
      }

      bridge.login();
    } else if (this.platformType === PlatformType.Web) {
      this.logger.trace('[Auth] Starting PKCE login flow for webapp');

      const verifier = generateCodeVerifier();
      this.localStorageService.setItem(
        LocalStorageKeys.PKCE_VERIFIER,
        verifier,
      );

      const challenge = await generateCodeChallenge(verifier);

      const params = new URLSearchParams({
        response_type: 'code',
        client_id: this.config.clientId,
        redirect_uri: this.config.redirectUri,
        scope: this.config.scope,
        audience: this.config.audience,
        code_challenge: challenge,
        code_challenge_method: 'S256',
        prompt: 'login',
      });

      const url = `${this.config.domain}/authorize?${params.toString()}`;
      this.logger.trace(`[Auth] Redirecting to: ${url}`);
      this.adapter.openAuthUrl(url);
    } else if (this.platformType === PlatformType.Capacitor) {
      this.logger.trace('[AuthService] login() called');
      await this.mobileTokenManager?.clearTokens();
      const url = await this.buildAuthUrlForCapacitor();
      this.logger.trace('[AuthService] Opening auth URL with adapter');
      this.adapter.openAuthUrl(url);
    }
  }

  /** Web Auth Flow */
  handleCallback(): void {
    const urlParams = new URLSearchParams(window.location.search);
    const code = urlParams.get('code');

    if (code) {
      this.logger.trace('[Auth] Authorization code received from callback');

      this.webTokenManager?.exchangeCodeForToken(code).subscribe({
        next: (tokens: AuthResponse) => {
          this.logger.trace('[Auth] Tokens received successfully');

          this.localStorageService.setItem(
            LocalStorageKeys.ACCESS_TOKEN,
            tokens.access_token,
          );
          if (tokens.refresh_token) {
            this.localStorageService.setItem(
              LocalStorageKeys.REFRESH_TOKEN,
              tokens.refresh_token,
            );
          }

          // Using native one instead of Angular Router to avoid angular navigation lifecycle
          window.history.replaceState(
            {},
            document.title,
            window.location.pathname,
          );

          this.authSuccess$.next();
        },
        error: (err: any) => {
          this.logger.error(`[Auth] Token exchange failed ${err}`);
          this.webTokenManager?.clearTokens();
        },
      });
    }
  }
  initializeAuth() {
    return this.webTokenManager?.initializeAuth();
  }
  async getUserInfoForWeb() {
    const accessToken = this.webTokenManager?.getAccessToken();
    if (!accessToken) {
      this.logger.error(
        '[Auth] No access token available for user info request',
      );
      return;
    }

    try {
      const userInfoUrl = this.config.userInfoUrl as string;
      const userInfo = await firstValueFrom(
        this.http.get<any>(userInfoUrl as string, {
          headers: new HttpHeaders({
            Authorization: `Bearer ${accessToken}`,
          }),
        }),
      );

      this.userInfo$.next(userInfo);
      this.userInfoSignal.set(userInfo);
      this.logger.trace('[Auth] User info loaded successfully');
    } catch (error) {
      this.logger.error(`[Auth] Failed to fetch user info: ${error}`);
    }
  }
  async getUserInfoForCapacitor() {
    try {
      const accessToken = await this.mobileTokenManager?.getValidAccessToken();
      if (!accessToken) {
        this.logger.error('[Auth] No valid access token for user info');
        return;
      }
      this.logger.audit('[Capacitor] Fetching user info:');
      const userInfoUrl = this.config.userInfoUrl as string;
      const response = await Http.request({
        url: userInfoUrl,
        method: 'GET' as any,
        headers: {
          Authorization: `Bearer ${accessToken}`,
          Accept: 'application/json',
          'Content-Type': 'application/json',
        },
      });

      if (response.status !== 200) {
        throw new Error(
          `HTTP ${response.status}: ${JSON.stringify(response.data)}`,
        );
      }

      if (!response.data) {
        throw new Error('Empty response data');
      }
      this.userInfo$.next(response.data);
      this.userInfoSignal.set(response.data);
      this.logger.log(response.data);
    } catch (error: any) {
      this.logger.error(`[Capacitor] User info failed:`);
      this.logger.error(`Full error:${error}`);
    }
  }

  async getUserInfo() {
    if (this.platformType === PlatformType.Web) {
      await this.getUserInfoForWeb();
    } else if (this.platformType === PlatformType.Capacitor) {
      await this.getUserInfoForCapacitor();
    }
  }

  /** Capacitor Auth Flow */
  async buildAuthUrlForCapacitor(): Promise<string> {
    const codeVerifier = generateCodeVerifier();

    try {
      await this.preferencesCapacitorService.setItem(
        PreferencesPluginCapacitorKeys.PKCE_CODE_VERIFIER,
        codeVerifier,
      );
      this.logger.log('[AuthService] PKCE verifier stored successfully');
    } catch (storageError: any) {
      throw new Error(`Storage error: ${storageError.message}`);
    }
    const codeChallenge = await generateCodeChallenge(codeVerifier);

    const params = new URLSearchParams({
      response_type: 'code',
      client_id: this.config.clientId,
      redirect_uri: this.config.redirectUri,
      scope: this.config.scope,
      code_challenge: codeChallenge,
      code_challenge_method: 'S256',
      prompt: 'login',
      max_age: '0',
    });

    const url = `${this.config.domain}authorize?${params.toString()}`;
    this.logger.log(`[AuthService] Auth URL built: ${url}`);
    return url;
  }

  private setupCapacitorListener(): void {
    this.logger.log('[AuthService] Setting up Capacitor deep-link listener');

    App.addListener('appStateChange', ({ isActive }) => {
      this.logger.log(
        `[AuthService] App state changed: ${isActive ? 'active' : 'background'}`,
      );
    });

    App.addListener('appUrlOpen', (data: any) => {
      this.logger.log(`[AuthService] - URL received: ${data.url}`);

      const url = data.url;
      const code = new URL(url).searchParams.get('code');

      if (code) {
        this.logger.log(
          `[AuthService] CODE FOUND: ${code.substring(0, 20)}...`,
        );
        this.mobileTokenManager?.exchangeCodeForToken(code).subscribe({
          next: async (response: any) => {
            this.logger.log('[AuthService] - Capacitor login SUCCESS');
            await Browser.close()
              .then(() => {
                this.logger.log('[AuthService] - Browser closed');
              })
              .catch((err) => {
                this.logger.log(`[AuthService] Browser.close(): ${err}`);
              });
            this.authSuccess$.next();
          },
          error: (err: { message: any; toString: () => any }) => {
            const errorMsg =
              err?.message || err?.toString() || 'Token exchange failed';
            this.logger.error(
              `[AuthService] Token exchange failed: ${errorMsg}`,
            );
            this.logger.error(`[AuthService] Full error details: ${err}`);

            try {
              Browser.close();
              this.logger.log(`[AuthService] Browser closed on error`);
            } catch (error) {
              this.logger.log(`[AuthService] Browser.close() error: ${error}`);
            }
            this.mobileTokenManager?.clearTokens();
            this.authError$.next(errorMsg);
          },
        });
      } else {
        this.logger.warn(`[AuthService] No code in URL: ${url}`);
      }
    });
  }

  async getValidAccessTokenForCapacitor(): Promise<any> {
    try {
      return await this.mobileTokenManager?.getValidAccessToken();
    } catch (error: any) {
      if (error?.message === 'AUTH_ERROR_NO_REFRESH_TOKEN') {
        this.authError$.next('AUTH_ERROR_NO_REFRESH_TOKEN');
      }
      return null;
    }
  }
}
 