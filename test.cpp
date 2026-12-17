
#include <iostream>
#include <sstream>
#include <string>
#include <functional>
#include <streambuf>
#include "network.h"

using namespace std;

// Check whether a test passed or failed.
bool check(bool condition, const string& description,
           int& passed, int& failed) {
    if (condition) {
        cout << "[PASS] " << description << "\n";
        ++passed;
    } else {
        cout << "[FAIL] " << description << "\n";
        ++failed;
    }

    return condition;
}

// Capture output from a function so we can test its results.
string captureOutput(const function<void()>& action) {
    ostringstream output;
    streambuf* oldBuffer = cout.rdbuf(output.rdbuf());

    action();

    cout.rdbuf(oldBuffer);

    return output.str();
}

int main() {
    int passed = 0;
    int failed = 0;

    cout << "\n";
    cout << "============================================\n";
    cout << "   SOCIAL NETWORK ANALYZER - TEST SUITE\n";
    cout << "============================================\n";

    Network network;

    // ==========================================
    // 1. USER MANAGEMENT TESTS
    // ==========================================

    cout << "\n========== USER MANAGEMENT TESTS ==========\n";

    check(network.getUserCount() == 0,
          "New network starts empty", passed, failed);

    check(!network.addUser("   "),
          "Whitespace-only username is rejected", passed, failed);

    check(network.addUser("Alice"),
          "Add Alice", passed, failed);

    check(network.addUser("Bob"),
          "Add Bob", passed, failed);

    check(network.addUser("Charlie"),
          "Add Charlie", passed, failed);

    check(network.addUser("David"),
          "Add David", passed, failed);

    check(network.addUser("Emma"),
          "Add Emma", passed, failed);

    check(network.addUser("Kaur"),
          "Add Kaur", passed, failed);

    check(!network.addUser("Alice"),
          "Duplicate username is rejected", passed, failed);

    check(network.getUserCount() == 6,
          "User count remains correct after duplicate attempt",
          passed, failed);

    string output = captureOutput([&network]() {
        network.searchUser("Alice");
    });

    check(output.find("User found") != string::npos,
          "Existing user can be searched", passed, failed);

    output = captureOutput([&network]() {
        network.searchUser("Unknown");
    });

    check(output.find("does not exist") != string::npos,
          "Unknown user is reported", passed, failed);


    // ==========================================
    // 2. FRIENDSHIP TESTS
    // ==========================================

    cout << "\n========== FRIENDSHIP TESTS ==========\n";

    check(network.addFriendship("Alice", "Bob"),
          "Add Alice-Bob friendship", passed, failed);

    check(network.addFriendship("Alice", "Charlie"),
          "Add Alice-Charlie friendship", passed, failed);

    check(network.addFriendship("Bob", "Charlie"),
          "Add Bob-Charlie friendship", passed, failed);

    check(network.addFriendship("Charlie", "David"),
          "Add Charlie-David friendship", passed, failed);

    check(!network.addFriendship("Alice", "Bob"),
          "Duplicate friendship is rejected", passed, failed);

    check(!network.addFriendship("Alice", "Alice"),
          "Self-friendship is rejected", passed, failed);

    check(!network.addFriendship("Alice", "Unknown"),
          "Friendship with unknown user is rejected", passed, failed);

    check(network.getFriendshipCount() == 4,
          "Friendship count is correct", passed, failed);


    // ==========================================
    // 3. NETWORK ANALYSIS TESTS
    // ==========================================

    cout << "\n========== NETWORK ANALYSIS TESTS ==========\n";

    // Test mutual friends.
    output = captureOutput([&network]() {
        network.findMutualFriends("Alice", "Bob");
    });

    check(output.find("Charlie") != string::npos,
          "Mutual friend Charlie is found", passed, failed);

    // Test BFS shortest path.
    output = captureOutput([&network]() {
        network.findShortestPath("Alice", "David");
    });

    check(output.find("Alice -> Charlie -> David") != string::npos,
          "BFS finds shortest path", passed, failed);

    check(output.find("Total connections: 2") != string::npos,
          "BFS reports two connections", passed, failed);

    // Test BFS when both users are the same.
    output = captureOutput([&network]() {
        network.findShortestPath("Alice", "Alice");
    });

    check(output.find("Total connections: 0") != string::npos,
          "BFS handles same start and destination", passed, failed);

    // Test DFS connected groups.
    output = captureOutput([&network]() {
        network.findConnectedGroups();
    });

    check(output.find("Total connected groups: 3") != string::npos,
          "DFS finds three connected groups", passed, failed);

    // Test complete network display.
    output = captureOutput([&network]() {
        network.displayCompleteNetwork();
    });

    check(output.find("Alice ->") != string::npos,
          "Complete network display lists adjacency",
          passed, failed);

    // Test network statistics.
    output = captureOutput([&network]() {
        network.displayNetworkStatistics();
    });

    check(output.find("Total registered users: 6") != string::npos,
          "Statistics report user count", passed, failed);

    check(output.find("Total friendships: 4") != string::npos,
          "Statistics report friendship count", passed, failed);

    check(output.find("Connected groups: 3") != string::npos,
          "Statistics report connected groups", passed, failed);

    check(output.find("Emma") != string::npos,
          "Statistics identify users without friends",
          passed, failed);


    // ==========================================
    // 4. REMOVAL AND EDGE-CASE TESTS
    // ==========================================

    cout << "\n========== REMOVAL AND EDGE-CASE TESTS ==========\n";

    check(network.removeFriendship("Charlie", "David"),
          "Remove existing friendship", passed, failed);

    check(network.getFriendshipCount() == 3,
          "Friendship count updates after removal",
          passed, failed);

    check(!network.removeFriendship("Charlie", "David"),
          "Removing the same friendship twice is rejected",
          passed, failed);

    // Test path after removing a friendship.
    output = captureOutput([&network]() {
        network.findShortestPath("Alice", "David");
    });

    check(output.find("No connection path exists") != string::npos,
          "BFS handles disconnected users", passed, failed);

    // Test a user with no friends.
    output = captureOutput([&network]() {
        network.displayUserFriends("Emma");
    });

    check(output.find("no friends") != string::npos,
          "User with no friends is handled", passed, failed);

    // Test mutual-friend search with an unknown user.
    output = captureOutput([&network]() {
        network.findMutualFriends("Alice", "Unknown");
    });

    check(output.find("do not exist") != string::npos,
          "Mutual-friend search handles unknown user",
          passed, failed);


    // ==========================================
    // 5. EMPTY NETWORK TESTS
    // ==========================================

    cout << "\n========== EMPTY NETWORK TESTS ==========\n";

    Network emptyNetwork;

    output = captureOutput([&emptyNetwork]() {
        emptyNetwork.displayAllUsers();
    });

    check(output.find("empty") != string::npos,
          "Empty network display is handled", passed, failed);

    output = captureOutput([&emptyNetwork]() {
        emptyNetwork.findConnectedGroups();
    });

    check(output.find("empty") != string::npos,
          "DFS handles empty network", passed, failed);

    output = captureOutput([&emptyNetwork]() {
        emptyNetwork.displayNetworkStatistics();
    });

    check(output.find("Total registered users: 0") != string::npos,
          "Statistics handle empty network", passed, failed);


    // ==========================================
    // 6. LARGER NETWORK TESTS - 25 USERS
    // ==========================================

    cout << "\n========== LARGER NETWORK TESTS ==========\n";

    Network largeNetwork;
    bool setupSuccessful = true;

    // Create 25 users.
    captureOutput([&]() {
        for (int i = 1; i <= 25; ++i) {
            stringstream nameStream;
            nameStream << "User" << i;

            if (!largeNetwork.addUser(nameStream.str())) {
                setupSuccessful = false;
            }
        }

        // Connect the users in a chain.
        // User1 -> User2 -> User3 ... -> User25
        for (int i = 1; i < 25; ++i) {
            stringstream firstName;
            stringstream secondName;

            firstName << "User" << i;
            secondName << "User" << i + 1;

            if (!largeNetwork.addFriendship(
                    firstName.str(), secondName.str())) {
                setupSuccessful = false;
            }
        }
    });

    check(setupSuccessful,
          "Create a network with 25 users and 24 friendships",
          passed, failed);

    check(largeNetwork.getUserCount() == 25,
          "Large network contains 25 users",
          passed, failed);

    check(largeNetwork.getFriendshipCount() == 24,
          "Large network contains 24 friendships",
          passed, failed);

    // Test BFS across all 25 users.
    output = captureOutput([&largeNetwork]() {
        largeNetwork.findShortestPath("User1", "User25");
    });

    check(output.find("Total connections: 24") != string::npos,
          "BFS finds shortest path through 25 users",
          passed, failed);

    // Test DFS on the larger network.
    output = captureOutput([&largeNetwork]() {
        largeNetwork.findConnectedGroups();
    });

    check(output.find("Total connected groups: 1") != string::npos,
          "DFS identifies one connected group in large network",
          passed, failed);

    // User3 is a mutual friend of User2 and User4.
    output = captureOutput([&largeNetwork]() {
        largeNetwork.findMutualFriends("User2", "User4");
    });

    check(output.find("User3") != string::npos,
          "Mutual-friend search works in large network",
          passed, failed);

    cout << "Large network testing completed.\n";


    // ==========================================
    // 7. FINAL TEST RESULTS
    // ==========================================

    cout << "\n";
    cout << "============================================\n";
    cout << "                 TEST SUMMARY\n";
    cout << "============================================\n";

    cout << "Passed: " << passed << "\n";
    cout << "Failed: " << failed << "\n";
    cout << "Total:  " << passed + failed << "\n";

    if (failed == 0) {
        cout << "\nALL TESTS PASSED!\n";
    } else {
        cout << "\nSOME TESTS FAILED. Review the output above.\n";
    }

    cout << "============================================\n";

    return failed == 0 ? 0 : 1;
}
