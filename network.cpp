
#include "network.h"

#include <algorithm>
#include <queue>
#include <stack>
#include <unordered_set>
#include <iomanip>

// Start assigning user IDs at 1001.
Network::Network() : nextUserId(1001) {
}

// Add a new user to the network.
bool Network::addUser(const string& username) {
    if (username.find_first_not_of(" \t\n\r") == string::npos) {
        cout << "Error: Username cannot be empty.\n";
        return false;
    }

    if (users.find(username) != users.end()) {
        cout << "Error: User already exists.\n";
        return false;
    }

    User newUser;
    newUser.id = nextUserId++;
    newUser.friends.clear();

    users[username] = newUser;

    cout << "User '" << username << "' added successfully!\n";
    cout << "Assigned user ID: " << newUser.id << "\n";
    return true;
}

// Search for a user by username.
bool Network::searchUser(const string& username) const {
    unordered_map<string, User>::const_iterator it = users.find(username);

    if (it == users.end()) {
        cout << "\nUser '" << username << "' does not exist.\n";
        return false;
    }

    cout << "\nUser found!\n";
    cout << "Username: " << username << "\n";
    cout << "User ID: " << it->second.id << "\n";
    cout << "Number of friends: " << it->second.friends.size() << "\n";
    return true;
}

// Display every user in the network.
void Network::displayAllUsers() const {
    if (users.empty()) {
        cout << "\nThe social network is empty.\n";
        return;
    }

    vector<string> names;

    for (unordered_map<string, User>::const_iterator it = users.begin();
         it != users.end(); ++it) {
        names.push_back(it->first);
    }

    sort(names.begin(), names.end());

    cout << "\n========== ALL REGISTERED USERS ==========\n";

    for (size_t i = 0; i < names.size(); ++i) {
        const User& user = users.at(names[i]);

        cout << "ID: " << user.id
             << " | Username: " << names[i]
             << " | Friends: " << user.friends.size() << "\n";
    }

    cout << "Total users: " << users.size() << "\n";
}

// Display the friends of one user.
void Network::displayUserFriends(const string& username) const {
    unordered_map<string, User>::const_iterator it = users.find(username);

    if (it == users.end()) {
        cout << "\nError: User does not exist.\n";
        return;
    }

    vector<string> friends = it->second.friends;
    sort(friends.begin(), friends.end());

    cout << "\n========== FRIEND LIST ==========\n";
    cout << "User: " << username << " (ID: " << it->second.id << ")\n";

    if (friends.empty()) {
        cout << "This user has no friends yet.\n";
        return;
    }

    for (size_t i = 0; i < friends.size(); ++i) {
        cout << "- " << friends[i] << "\n";
    }

    cout << "Total friends: " << friends.size() << "\n";
}

// Add a friendship between two users.
// Friendships are undirected, so both users get added to each other's lists.
bool Network::addFriendship(const string& user1, const string& user2) {
    unordered_map<string, User>::iterator first = users.find(user1);
    unordered_map<string, User>::iterator second = users.find(user2);

    if (first == users.end() || second == users.end()) {
        cout << "Error: Both users must exist first.\n";
        return false;
    }

    if (user1 == user2) {
        cout << "Error: A user cannot be friends with themselves.\n";
        return false;
    }

    if (find(first->second.friends.begin(),
             first->second.friends.end(), user2)
        != first->second.friends.end()) {
        cout << "Error: Friendship already exists.\n";
        return false;
    }

    first->second.friends.push_back(user2);
    second->second.friends.push_back(user1);

    cout << "Friendship created successfully between "
         << user1 << " and " << user2 << "!\n";

    return true;
}

// Remove a friendship from both users' friend lists.
bool Network::removeFriendship(const string& user1, const string& user2) {
    unordered_map<string, User>::iterator first = users.find(user1);
    unordered_map<string, User>::iterator second = users.find(user2);

    if (first == users.end() || second == users.end()) {
        cout << "Error: One or both users do not exist.\n";
        return false;
    }

    vector<string>& friends1 = first->second.friends;
    vector<string>& friends2 = second->second.friends;

    vector<string>::iterator it1 =
        find(friends1.begin(), friends1.end(), user2);

    vector<string>::iterator it2 =
        find(friends2.begin(), friends2.end(), user1);

    if (it1 == friends1.end() || it2 == friends2.end()) {
        cout << "Error: These users are not friends.\n";
        return false;
    }

    friends1.erase(it1);
    friends2.erase(it2);

    cout << "Friendship between " << user1 << " and " << user2
         << " removed successfully!\n";

    return true;
}

// Find users who are friends with both selected users.
void Network::findMutualFriends(const string& user1,
                                const string& user2) const {
    unordered_map<string, User>::const_iterator first = users.find(user1);
    unordered_map<string, User>::const_iterator second = users.find(user2);

    if (first == users.end() || second == users.end()) {
        cout << "Error: One or both users do not exist.\n";
        return;
    }

    unordered_set<string> firstFriends(
        first->second.friends.begin(),
        first->second.friends.end());

    vector<string> mutual;

    for (size_t i = 0; i < second->second.friends.size(); ++i) {
        const string& friendName = second->second.friends[i];

        if (firstFriends.find(friendName) != firstFriends.end()) {
            mutual.push_back(friendName);
        }
    }

    sort(mutual.begin(), mutual.end());

    cout << "\n========== MUTUAL FRIENDS ==========\n";
    cout << user1 << " and " << user2 << " have "
         << mutual.size() << " mutual friend(s).\n";

    if (mutual.empty()) {
        cout << "No mutual friends found.\n";
    } else {
        for (size_t i = 0; i < mutual.size(); ++i) {
            cout << "- " << mutual[i] << "\n";
        }
    }
}

// Use BFS to find the shortest connection path.
void Network::findShortestPath(const string& start,
                               const string& destination) const {
    if (users.find(start) == users.end() ||
        users.find(destination) == users.end()) {
        cout << "Error: One or both users do not exist.\n";
        return;
    }

    if (start == destination) {
        cout << "\nBoth users are the same.\n";
        cout << "Path: " << start << "\n";
        cout << "Total connections: 0\n";
        return;
    }

    queue<string> pending;
    unordered_set<string> visited;
    unordered_map<string, string> parent;

    pending.push(start);
    visited.insert(start);

    bool found = false;

    while (!pending.empty() && !found) {
        string current = pending.front();
        pending.pop();

        vector<string> neighbors = users.at(current).friends;
        sort(neighbors.begin(), neighbors.end());

        for (size_t i = 0; i < neighbors.size(); ++i) {
            const string& neighbor = neighbors[i];

            if (visited.find(neighbor) == visited.end()) {
                visited.insert(neighbor);
                parent[neighbor] = current;

                if (neighbor == destination) {
                    found = true;
                    break;
                }

                pending.push(neighbor);
            }
        }
    }

    cout << "\n========== BFS SHORTEST PATH ==========\n";

    if (!found) {
        cout << "No connection path exists between "
             << start << " and " << destination << ".\n";
        return;
    }

    // Follow the parent links to rebuild the path.
    vector<string> path;
    string current = destination;

    while (current != start) {
        path.push_back(current);
        current = parent.at(current);
    }

    path.push_back(start);
    reverse(path.begin(), path.end());

    cout << "Shortest connection path:\n";

    for (size_t i = 0; i < path.size(); ++i) {
        cout << path[i];

        if (i + 1 < path.size()) {
            cout << " -> ";
        }
    }

    cout << "\nTotal connections: " << path.size() - 1 << "\n";
}

// Count connected groups using DFS.
int Network::countConnectedGroups() const {
    unordered_set<string> visited;
    int groups = 0;

    for (unordered_map<string, User>::const_iterator it = users.begin();
         it != users.end(); ++it) {
        if (visited.find(it->first) != visited.end()) {
            continue;
        }

        ++groups;

        stack<string> pending;
        pending.push(it->first);
        visited.insert(it->first);

        while (!pending.empty()) {
            string current = pending.top();
            pending.pop();

            const vector<string>& neighbors = users.at(current).friends;

            for (size_t i = 0; i < neighbors.size(); ++i) {
                if (visited.find(neighbors[i]) == visited.end()) {
                    visited.insert(neighbors[i]);
                    pending.push(neighbors[i]);
                }
            }
        }
    }

    return groups;
}

// Display all connected groups using DFS.
void Network::findConnectedGroups() const {
    if (users.empty()) {
        cout << "\nThe social network is empty.\n";
        return;
    }

    vector<string> names;

    for (unordered_map<string, User>::const_iterator it = users.begin();
         it != users.end(); ++it) {
        names.push_back(it->first);
    }

    sort(names.begin(), names.end());

    unordered_set<string> visited;
    int groupNumber = 0;

    cout << "\n========== CONNECTED GROUPS (DFS) ==========\n";

    for (size_t i = 0; i < names.size(); ++i) {
        if (visited.find(names[i]) != visited.end()) {
            continue;
        }

        ++groupNumber;

        stack<string> pending;
        vector<string> members;

        pending.push(names[i]);
        visited.insert(names[i]);

        while (!pending.empty()) {
            string current = pending.top();
            pending.pop();

            members.push_back(current);

            vector<string> neighbors = users.at(current).friends;
            sort(neighbors.rbegin(), neighbors.rend());

            for (size_t j = 0; j < neighbors.size(); ++j) {
                if (visited.find(neighbors[j]) == visited.end()) {
                    visited.insert(neighbors[j]);
                    pending.push(neighbors[j]);
                }
            }
        }

        sort(members.begin(), members.end());

        cout << "\nGroup " << groupNumber << ": ";

        for (size_t j = 0; j < members.size(); ++j) {
            cout << members[j];

            if (j + 1 < members.size()) {
                cout << ", ";
            }
        }

        cout << "\nGroup size: " << members.size() << " user(s)\n";
    }

    cout << "\nTotal connected groups: " << groupNumber << "\n";
}

// Display every user and their adjacency list.
void Network::displayCompleteNetwork() const {
    if (users.empty()) {
        cout << "\nThe social network is empty.\n";
        return;
    }

    vector<string> names;

    for (unordered_map<string, User>::const_iterator it = users.begin();
         it != users.end(); ++it) {
        names.push_back(it->first);
    }

    sort(names.begin(), names.end());

    cout << "\n========== COMPLETE SOCIAL NETWORK ==========\n";
    cout << "Each friendship connects two users.\n\n";

    for (size_t i = 0; i < names.size(); ++i) {
        vector<string> friends = users.at(names[i]).friends;
        sort(friends.begin(), friends.end());

        cout << names[i] << " -> ";

        if (friends.empty()) {
            cout << "No friends";
        } else {
            for (size_t j = 0; j < friends.size(); ++j) {
                cout << friends[j];

                if (j + 1 < friends.size()) {
                    cout << ", ";
                }
            }
        }

        cout << "\n";
    }

    cout << "\nTotal users: " << users.size()
         << " | Total friendships: " << getFriendshipCount() << "\n";
}

// Display statistics about the network.
void Network::displayNetworkStatistics() const {
    cout << "\n========== NETWORK STATISTICS ==========\n";

    if (users.empty()) {
        cout << "Total registered users: 0\n";
        cout << "Total friendships: 0\n";
        cout << "Connected groups: 0\n";
        cout << "Average friends per user: 0\n";
        cout << "No users are registered yet.\n";
        return;
    }

    int totalUsers = getUserCount();
    int totalFriendships = getFriendshipCount();
    size_t highestCount = 0;

    vector<string> mostConnected;
    vector<string> noFriends;

    for (unordered_map<string, User>::const_iterator it = users.begin();
         it != users.end(); ++it) {
        size_t count = it->second.friends.size();

        if (count > highestCount) {
            highestCount = count;
            mostConnected.clear();
            mostConnected.push_back(it->first);
        } else if (count == highestCount && count > 0) {
            mostConnected.push_back(it->first);
        }

        if (count == 0) {
            noFriends.push_back(it->first);
        }
    }

    sort(mostConnected.begin(), mostConnected.end());
    sort(noFriends.begin(), noFriends.end());

    // Each friendship appears in two friend lists.
    double average =
        static_cast<double>(totalFriendships * 2) / totalUsers;

    cout << "Total registered users: " << totalUsers << "\n";
    cout << "Total friendships: " << totalFriendships << "\n";
    cout << "Connected groups: " << countConnectedGroups() << "\n";

    cout << fixed << setprecision(2);
    cout << "Average friends per user: " << average << "\n";

    cout << "\nMost-connected user(s):\n";

    if (highestCount == 0) {
        cout << "None yet (no friendships exist).\n";
    } else {
        for (size_t i = 0; i < mostConnected.size(); ++i) {
            cout << "- " << mostConnected[i] << " ("
                 << highestCount << " friends)\n";
        }
    }

    cout << "\nUsers with no friends:\n";

    if (noFriends.empty()) {
        cout << "None\n";
    } else {
        for (size_t i = 0; i < noFriends.size(); ++i) {
            cout << "- " << noFriends[i] << "\n";
        }
    }
}

// Return the total number of users.
int Network::getUserCount() const {
    return static_cast<int>(users.size());
}

// Return the total number of friendships.
// Each undirected friendship is stored twice.
int Network::getFriendshipCount() const {
    int totalFriendLinks = 0;

    for (unordered_map<string, User>::const_iterator it = users.begin();
         it != users.end(); ++it) {
        totalFriendLinks +=
            static_cast<int>(it->second.friends.size());
    }

    return totalFriendLinks / 2;
}
