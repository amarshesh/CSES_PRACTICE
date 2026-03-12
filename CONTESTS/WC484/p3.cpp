#include <bits/stdc++.h>
using namespace std;

class BidNode
{
public:
    int userId;
    int itemId;
    int bidAmount;
    BidNode *next;

    BidNode(int u, int i, int b)
    {
        userId = u;
        itemId = i;
        bidAmount = b;
        next = nullptr;
    }
};

class AuctionSystem
{
public:
    BidNode *head;

    AuctionSystem()
    {
        head = nullptr;
    }
    void addBid(int userId, int itemId, int bidAmount)
    {
        BidNode *newBid = new BidNode(userId, itemId, bidAmount);
        BidNode *temp = this->head;
        while (temp != nullptr)
        {
            if (temp->userId == userId and temp->itemId == itemId)
            {
                temp->bidAmount = bidAmount;
                return;
            }
            temp = temp->next;
        }
        // else add at the last
        if (this->head == nullptr)
        {
            head = newBid;
        }
        else
        {
            BidNode *curr = head;
            while (curr->next != nullptr)
            {
                curr = curr->next;
            }
            curr->next = newBid;
        }
        return;
    }

    void updateBid(int userId, int itemId, int newAmount)
    {
        BidNode *temp = head;
        while (temp != nullptr)
        {
            if (temp->userId == userId && temp->itemId == itemId)
            {
                temp->bidAmount = newAmount;
                return;
            }
            temp = temp->next;
        }
    }

    void removeBid(int userId, int itemId) {
        BidNode* temp = head;
        BidNode* prev = nullptr;

        while (temp != nullptr) {
            if (temp->userId == userId && temp->itemId == itemId) {
                if (prev == nullptr) {
                    head = temp->next;
                } else {
                    prev->next = temp->next;
                }
                delete temp;
                return;
            }
            prev = temp;
            temp = temp->next;
        }
    }


    int getHighestBidder(int itemId)
    {
        BidNode *temp = head;
        int maxBid = INT_MIN;
        int bidderId = -1;

        while (temp != nullptr)
        {
            if (temp->itemId == itemId && temp->bidAmount > maxBid)
            {
                maxBid = temp->bidAmount;
                bidderId = temp->userId;
            }
            temp = temp->next;
        }
        return bidderId;
    }
};
