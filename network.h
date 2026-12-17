
#ifndef NETWORK_H
#define NETWORK_H

#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>

using namespace std;

class Network {
private:
    // Each user has an ID and a list of friends.
    struct User {
        int id;
        vector<string> friends;
    };

    // Username is the key, and User is the stored information.
    unordered_map<string, User> users;

    int nextUserId;

    int countConnectedGroups() const;

public:
    Network();

    // User management
    bool addUser(const string& username);
    bool searchUser(const string& username) const;
    void displayAllUsers() const;
    void displayUserFriends(const string& username) const;

    // Friendship management
    bool addFriendship(const string& user1, const string& user2);
    bool removeFriendship(const string& user1, const string& user2);

    // Network analysis
    void findMutualFriends(const string& user1, const string& user2) const;
    void findShortestPath(const string& start, const string& destination) const;
    void findConnectedGroups() const;
    void displayCompleteNetwork() const;
    void displayNetworkStatistics() const;

    // Utility functions
    int getUserCount() const;
    int getFriendshipCount() const;
};

#endif
