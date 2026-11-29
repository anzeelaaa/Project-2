Smart Campus Navigation and Facility Management System
CSCE 2100 - Project 2

DESCRIPTION
Project 2 is a C++ menu program that helps users find campus facilities and
navigate between campus buildings. It loads buildings, walkway connections,
facilities, and departments from text files, rejects invalid records with
warnings, and prints a load summary for each file.

FEATURES
- View all facilities in file order with the total count
- Search for a facility by ID using a custom hash table 
- Detect and report hash table collisions 
- View the campus graph: each building and its connected buildings
- Display total buildings, total connections, and each building's degree
- Find all buildings reachable from a starting building using BFS, with distances
- Find the shortest path (fewest connections) between two buildings using BFS
- Graph connectivity report: highest-degree buildings, isolated buildings, and connected components
- Reject invalid records (wrong field count, empty fields, duplicates,
  unknown buildings) with warnings showing the file name, line number, and reason

- Add departments under existing parent departments
- Search departments without considering capitalization
- Display the department hierarchy with indentation
- Display preorder, postorder, and level-order traversals
- Display department statistics, including total departments, leaf departments, and tree height
- Validate department records and reject duplicate names, unknown parents, empty fields, and multiple roots
- Handle empty department trees and missing department files without crashing

BUILD
From the project root directory:
    g++ -std=c++17 -Wall -Wextra -Iinclude src/*.cpp -o campus

RUN
Using the default data directory (data/):
    ./campus
Using a different data directory (optional argument):
    ./campus testdata/<folder>
The folder should contain buildings.txt, connections.txt, facilities.txt,
and departments.txt. A missing file is reported and treated as empty.

GRAPH REPRESENTATION
The campus graph is an undirected, unweighted adjacency list. Buildings are
stored in a vector in buildings.txt order, and each building has a vector of
neighbor indexes in the order connections were loaded. The same graph is used
for display, degrees, BFS reachability, shortest path, and the connectivity
report.

DEPARTMENT TREE REPRESENTATION

The department tree is a general tree that stores departments using parent-child relationships. Each node contains a department name, a parent pointer, and a vector of child pointers. Departments are stored in insertion order, and searching is case-insensitive.

Preorder and postorder traversals use recursion, while level-order traversal uses a queue. Department statistics include the total number of departments, leaf departments, and tree height. An empty tree has a height of N/A. Departments added through the menu are stored in memory only. All dynamically allocated department nodes are deleted when the program exits.

DIRECTORY LAYOUT
    include/              header files
                          BuildingLoader.h, Facility.h, FacilityLoader.h,
                          HashTable.h, CampusGraph.h, ConnectionLoader.h,
                          DepartmentTree.h
    src/                  source files
                          main.cpp, BuildingLoader.cpp, Facility.cpp,
                          FacilityLoader.cpp, HashTable.cpp,
                          CampusGraph.cpp, ConnectionLoader.cpp,
                          DepartmentTree.cpp
    data/                 sample input files
                          buildings.txt, connections.txt,
                          facilities.txt, departments.txt
    testdata/             team test data
    README.txt            this file
    design_document.txt   hash function, collision strategy,
                          graph representation, department tree,
                          main classes
    test_results.txt      recorded tests and results
    CONTRIBUTIONS.txt     team member contributions
    .gitignore            excludes the executable and editor files

TEAM MEMBERS

1. Nansu Baniya(username = nansubaniya-sudo): Member B, built the campus graph (adjacency list) and the connection loader, and wrote graph display, degree counts, BFS reachability, shortest path, and the connectivity report. Added the graph options to the menu, made the graph test files, wrote Tests 9-16 and 22-31, and wrote the graph parts of the design document and README.
2. Adebukola Adeyemi (username = buki8222-alt): Member C, implemented the department tree, department loading and validation, addition and searching, hierarchy display, preorder, postorder, and level-order traversals, department statistics, and memory cleanup. 
3. Anzeela Mahmood (username = anzeelaaa) - Member A: facility records, custom hash table, ID search, name and category search, category report

