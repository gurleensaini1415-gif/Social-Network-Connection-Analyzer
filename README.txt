
SOCIAL NETWORK CONNECTION ANALYZER
Course: CS 1121 - Computer Science II
University of Idaho
Final Project

GROUP MEMBERS
- Gurleen Kaur
- Nada Alaloul

PROJECT OVERVIEW
The Social Network Connection Analyzer is a C++ program
that simulates a social network using graphs and other
data structures. It allows users to manage friendships,
find mutual friends, discover shortest connection paths,
identify connected groups, and view network statistics.

PROJECT FILES
1. main.cpp
   Contains the main menu and user interaction.

2. network.h
   Contains the Network class and function declarations.

3. network.cpp
   Contains the implementation of the network features and algorithms.

4. test.cpp
   Contains automated tests for the project.

PROJECT FEATURES
- Add and search for users.
- Automatically assign a unique user ID.
- Display all registered users.
- Display a user's friends.
- Add and remove friendships.
- Find mutual friends.
- Find the shortest connection path using BFS.
- Find connected groups using DFS.
- Display the complete social network.
- Display network statistics.
- Handle invalid and duplicate inputs.

DATA STRUCTURES
- Undirected graph: Represents users as vertices and
  friendships as edges using adjacency lists.
- unordered_map: Stores users.
- vector: Stores each user's friends.
- unordered_set: Tracks visited users and mutual friends.
- queue: Used for BFS.
- stack: Used for DFS.

HOW TO COMPILE THE MAIN PROGRAM

g++ -std=c++11 -Wall main.cpp network.cpp -o testnetwork.exe

HOW TO RUN THE MAIN PROGRAM

.\testnetwork.exe

HOW TO COMPILE THE TEST PROGRAM

g++ -std=c++11 -Wall test.cpp network.cpp -o tests.exe

HOW TO RUN THE TEST PROGRAM

.\tests.exe

VISUAL STUDIO DEVELOPER POWERSHELL

Compile the main program:
cl /EHsc /std:c++17 main.cpp network.cpp /Fe:SocialNetworkAnalyzer.exe

Run the main program:
.\SocialNetworkAnalyzer.exe

Compile the automated tests:
cl /EHsc /std:c++17 test.cpp network.cpp /Fe:NetworkTests.exe

Run the automated tests:
.\NetworkTests.exe

ADDITIONAL NOTES
- User IDs start at 1001.
- Friendships are undirected.
- BFS is used to find the shortest path.
- DFS is used to find connected groups.
- The program stores information in memory.
- Data is not saved after exiting the program.

AUTOMATED TESTING RESULTS

Total tests: 45
Passed: 45
Failed: 0
Success rate: 100%

Testing includes user management, friendship management,
BFS, DFS, disconnected users, duplicate friendships,
empty networks, and a larger network containing
25 users and 24 friendships.

INDIVIDUAL CONTRIBUTIONS

Gurleen Kaur:
- Developed the initial program structure and main menu.
- Implemented adding users and displaying registered users.
- Organized basic prompts and output messages.
- Participated in debugging and input validation improvements.
- Compiled and manually tested the final C++ program.
- Tested BFS, DFS, mutual friends, and network edge cases.
- Ran and verified all 45 automated tests.
- Captured screenshots and documented final program outputs.
- Created and managed the GitHub repository.
- Prepared and updated README documentation.
- Revised and formatted the final project report.
- Responsible for the PowerPoint presentation, program demonstration, and video recording.

Nada Alaloul:
- Developed and improved the main network functionality.
- Implemented data structures, BFS, DFS, and mutual friend searches.
- Implemented individual user search and friend list display.
- Improved friendship management and duplicate prevention.
- Improved input validation, error handling, and output formatting.
- Removed unnecessary debug messages.
- Developed automated tests and tested larger networks.
- Verified program functionality and captured sample outputs.
- Prepared the initial final project report and documented the development process.

