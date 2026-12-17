
#include <iostream>
#include <string>
#include <sstream>
#include "network.h"

using namespace std;

// Display the main menu.
void displayMenu() {
    cout << "\n";
    cout << "================================================\n";
    cout << "       SOCIAL NETWORK CONNECTION ANALYZER       \n";
    cout << "================================================\n";

    cout << "                 USER MANAGEMENT                \n";
    cout << "  1. Add a User\n";
    cout << "  2. Search for a User\n";
    cout << "  3. Display All Users\n";
    cout << "  4. Display a User's Friends\n";

    cout << "              FRIENDSHIP MANAGEMENT             \n";
    cout << "  5. Add a Friendship\n";
    cout << "  6. Remove a Friendship\n";

    cout << "                 NETWORK ANALYSIS               \n";
    cout << "  7. Find Mutual Friends\n";
    cout << "  8. Find Shortest Path (BFS)\n";
    cout << "  9. Find Connected Groups (DFS)\n";
    cout << " 10. Display Complete Social Network\n";
    cout << " 11. Display Network Statistics\n";
    cout << " 12. Exit\n";

    cout << "================================================\n";
    cout << "Enter your choice (1-12): ";
}

// Read and check the menu choice.
bool getMenuChoice(int& choice) {
    string input;

    if (!getline(cin, input)) {
        return false;
    }

    stringstream ss(input);
    char extra;

    if (!(ss >> choice) || (ss >> extra)) {
        cout << "\nInvalid input. Please enter a number from 1 to 12.\n";
        choice = 0;
        return true;
    }

    if (choice < 1 || choice > 12) {
        cout << "\nInvalid choice. Please select between 1 and 12.\n";
    }

    return true;
}

// Read a username from the user.
bool getUsername(const string& prompt, string& username) {
    cout << prompt;

    if (!getline(cin, username)) {
        return false;
    }

    if (username.find_first_not_of(" \t\n\r") == string::npos) {
        cout << "Username cannot be empty.\n";
        username.clear();
    }

    return true;
}

// Main program.
int main() {
    Network socialNetwork;

    int choice = 0;
    string user1, user2;

    cout << "\n";
    cout << "***********************************************\n";
    cout << "*                                             *\n";
    cout << "*   WELCOME TO THE SOCIAL NETWORK ANALYZER    *\n";
    cout << "*                                             *\n";
    cout << "***********************************************\n";

    cout << "\nCreate users, manage friendships, and explore connections.\n";

    while (choice != 12) {
        displayMenu();

        if (!getMenuChoice(choice)) {
            cout << "\nInput closed. Exiting program.\n";
            break;
        }

        if (choice < 1 || choice > 12) {
            continue;
        }

        switch (choice) {
            case 1:
                if (!getUsername("\nEnter username: ", user1))
                    return 0;

                if (!user1.empty())
                    socialNetwork.addUser(user1);
                break;

            case 2:
                if (!getUsername("\nEnter username to search: ", user1))
                    return 0;

                if (!user1.empty())
                    socialNetwork.searchUser(user1);
                break;

            case 3:
                socialNetwork.displayAllUsers();
                break;

            case 4:
                if (!getUsername("\nEnter username: ", user1))
                    return 0;

                if (!user1.empty())
                    socialNetwork.displayUserFriends(user1);
                break;

            case 5:
                if (!getUsername("\nEnter first username: ", user1))
                    return 0;

                if (!getUsername("Enter second username: ", user2))
                    return 0;

                if (!user1.empty() && !user2.empty())
                    socialNetwork.addFriendship(user1, user2);
                break;

            case 6:
                if (!getUsername("\nEnter first username: ", user1))
                    return 0;

                if (!getUsername("Enter second username: ", user2))
                    return 0;

                if (!user1.empty() && !user2.empty())
                    socialNetwork.removeFriendship(user1, user2);
                break;

            case 7:
                if (!getUsername("\nEnter first username: ", user1))
                    return 0;

                if (!getUsername("Enter second username: ", user2))
                    return 0;

                if (!user1.empty() && !user2.empty())
                    socialNetwork.findMutualFriends(user1, user2);
                break;

            case 8:
                if (!getUsername("\nEnter starting username: ", user1))
                    return 0;

                if (!getUsername("Enter destination username: ", user2))
                    return 0;

                if (!user1.empty() && !user2.empty())
                    socialNetwork.findShortestPath(user1, user2);
                break;

            case 9:
                socialNetwork.findConnectedGroups();
                break;

            case 10:
                socialNetwork.displayCompleteNetwork();
                break;

            case 11:
                socialNetwork.displayNetworkStatistics();
                break;

            case 12:
                cout << "\nThank you for using the Social Network Connection Analyzer!\n";
                cout << "Goodbye!\n";
                break;
        }
    }

    return 0;
}
