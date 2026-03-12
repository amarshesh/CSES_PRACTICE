#include<bits/stdc++.h>
using namespace std;
class Router {
public:
    int memoryLimit;
    set<tuple<int, int, int>> packetSet;
    deque<tuple<int, int, int>> packetQueue;
    Router(int memoryLimit) {
        this->memoryLimit = memoryLimit;
        this->packetSet.clear();
        this->packetQueue.clear();
    }
    
    bool addPacket(int source, int destination, int timestamp) {
        if( packetSet.count({source, destination, timestamp}) ) {
            return false;
        }
        if(packetQueue.size() == memoryLimit){
            auto oldest = packetQueue.front();
            packetQueue.pop_front();
            packetSet.erase(oldest);
        }
        packetQueue.push_back({source, destination, timestamp});
        packetSet.insert({source, destination, timestamp});
        return true;
    }
    
    vector<int> forwardPacket() {
        if( packetQueue.empty() ) {
            return {};
        }else {
            auto packet = packetQueue.front();
            packetQueue.pop_front();
            packetSet.erase(packet);
            return { get<0>(packet), get<1>(packet), get<2>(packet) };
        }
    }
    
    int getCount(int destination, int startTime, int endTime) {
        int count = 0;
        for( const auto& packet : packetQueue ) {
            int dest = get<1>(packet);
            int time = get<2>(packet);
            if( dest == destination && time >= startTime && time <= endTime ) {
                count++;
            }
        }
        return count;
    }
};

/**
 * Your Router object will be instantiated and called as such:
 * Router* obj = new Router(memoryLimit);
 * bool param_1 = obj->addPacket(source,destination,timestamp);
 * vector<int> param_2 = obj->forwardPacket();
 * int param_3 = obj->getCount(destination,startTime,endTime);
 */

//  Design a data structure that can efficiently manage data packets in a network router. Each data packet consists of the following attributes:

// source: A unique identifier for the machine that generated the packet.
// destination: A unique identifier for the target machine.
// timestamp: The time at which the packet arrived at the router.
// Implement the Router class:

// Router(int memoryLimit): Initializes the Router object with a fixed memory limit.

// memoryLimit is the maximum number of packets the router can store at any given time.
// If adding a new packet would exceed this limit, the oldest packet must be removed to free up space.
// bool addPacket(int source, int destination, int timestamp): Adds a packet with the given attributes to the router.

// A packet is considered a duplicate if another packet with the same source, destination, and timestamp already exists in the router.
// Return true if the packet is successfully added (i.e., it is not a duplicate); otherwise return false.
// int[] forwardPacket(): Forwards the next packet in FIFO (First In First Out) order.

// Remove the packet from storage.
// Return the packet as an array [source, destination, timestamp].
// If there are no packets to forward, return an empty array.
// int getCount(int destination, int startTime, int endTime):

// Returns the number of packets currently stored in the router (i.e., not yet forwarded) that have the specified destination and have timestamps in the inclusive range [startTime, endTime].
// Note that queries for addPacket will be made in non-decreasing order of timestamp.