
// main.cpp
// Smart Campus Navigation and Facility Analytics System
// Integration of facility, graph, and department modules

#include <iostream>
#include <iomanip>
#include <vector>
#include <string>
#include "../include/BuildingLoader.h"
#include "../include/FacilityLoader.h"
#include "../include/HashTable.h"
#include "../include/CampusGraph.h"
#include "../include/ConnectionLoader.h"
#include "../include/DepartmentTree.h"

using namespace std;

// Remove surrounding whitespace
string trimInput(const string& text)
{
    size_t first = text.find_first_not_of(" \t\r\n");

    if (first == string::npos)
    {
        return "";
    }

    size_t last = text.find_last_not_of(" \t\r\n");

    return text.substr(first, last - first + 1);
}

// Display the final menu
void displayMenu()
{
    cout << "\nSMART CAMPUS NAVIGATION AND "
         << "FACILITY ANALYTICS SYSTEM\n" << endl;

    cout << "FACILITY MANAGEMENT" << endl;
    cout << "1. View all facilities" << endl;
    cout << "2. Search facility by ID" << endl;
    cout << "3. Search facility by name" << endl;
    cout << "4. Search facility by category" << endl;

    cout << "\nCAMPUS GRAPH" << endl;
    cout << "5. View campus graph" << endl;
    cout << "6. Display graph counts and degrees" << endl;
    cout << "7. Find reachable buildings (BFS)" << endl;
    cout << "8. Find shortest path (BFS)" << endl;

    cout << "\nDEPARTMENT TREE" << endl;
    cout << "9. Add department" << endl;
    cout << "10. Search department" << endl;
    cout << "11. Display department hierarchy" << endl;
    cout << "12. Preorder traversal" << endl;
    cout << "13. Postorder traversal" << endl;
    cout << "14. Level-order traversal" << endl;
    cout << "15. Department statistics" << endl;

    cout << "\nREPORTS" << endl;
    cout << "16. Facility category report" << endl;
    cout << "17. Graph connectivity report" << endl;

    cout << "\n18. Exit" << endl;
    cout << "\nEnter your choice: ";
}

int main(int argc, char* argv[])
{
    // Optional data directory
    string dataDir = "data";

    if (argc > 1)
    {
        dataDir = argv[1];
    }

    if (!dataDir.empty() &&
        dataDir.back() != '/' &&
        dataDir.back() != '\\')
    {
        dataDir += "/";
    }

    // Load campus buildings
    vector<string> buildings =
        loadBuildings(dataDir + "buildings.txt");

    // Create campus graph
    CampusGraph graph;

    for (const string& name : buildings)
    {
        graph.addBuilding(name);
    }

    // Load connections
    loadConnections(
        dataDir + "connections.txt", graph
    );

    // Create facility hash table
    HashTable facilities;
    vector<Facility> acceptedFacilities;

    // Load facilities
    loadFacilities(
        dataDir + "facilities.txt",
        buildings,
        facilities,
        acceptedFacilities
    );

    // Create and load department tree
    DepartmentTree departmentTree;

    departmentTree.loadFromFile(
        dataDir + "departments.txt"
    );

    string choice;

    do
    {
        displayMenu();

        // Read menu choice
        if (!getline(cin, choice))
        {
            if (cin.eof() || cin.bad())
            {
                break;
            }

            cin.clear();

            string discarded;
            getline(cin, discarded);

            cout << "Invalid input. Please try again."
                 << endl;

            continue;
        }

        choice = trimInput(choice);

        // Option 1: View all facilities
        if (choice == "1")
        {
            cout << "\nAll Facilities:" << endl;

            if (acceptedFacilities.empty())
            {
                cout << "No facilities are available."
                     << endl;
            }

            for (const Facility& facility : acceptedFacilities)
            {
                facility.display();
            }

            cout << "Total Facilities: "
                 << acceptedFacilities.size() << endl;
        }

        // Option 2: Search facility by ID
        else if (choice == "2")
        {
            string userID;

            cout << "Enter facility ID: ";
            getline(cin, userID);

            userID = normalizeFacilityID(trimInput(userID));

            if (!isValidFacilityID(userID))
            {
                cout << "Invalid facility ID format."
                     << endl;
            }
            else
            {
                const Facility* result =
                    facilities.search(userID);

                if (result != nullptr)
                {
                    cout << "\nFacility found!" << endl;
                    result->display();
                }
                else
                {
                    cout << "Facility " << userID
                         << " was not found." << endl;
                }
            }
        }

        // Option 3: Search facility by name
        else if (choice == "3")
        {
            string searchName;
            int count = 0;

            cout << "Enter facility name: ";
            getline(cin, searchName);

            searchName = trimInput(searchName);

            if (searchName.empty())
            {
                cout << "Facility name cannot be empty."
                     << endl;
                continue;
            }

            for (const Facility& facility : acceptedFacilities)
            {
                if (normalizeText(facility.getName()) ==
                    normalizeText(searchName))
                {
                    facility.display();
                    count++;
                }
            }

            if (count == 0)
            {
                cout << "No facilities found with that name."
                     << endl;
            }

            cout << "Total matches: " << count << endl;
        }

        // Option 4: Search facility by category
        else if (choice == "4")
        {
            string searchCategory;
            int count = 0;

            cout << "Enter facility category: ";
            getline(cin, searchCategory);

            searchCategory = trimInput(searchCategory);

            if (searchCategory.empty())
            {
                cout << "Facility category cannot be empty."
                     << endl;
                continue;
            }

            for (const Facility& facility : acceptedFacilities)
            {
                if (normalizeText(facility.getCategory()) ==
                    normalizeText(searchCategory))
                {
                    facility.display();
                    count++;
                }
            }

            if (count == 0)
            {
                cout << "No facilities found in that category."
                     << endl;
            }

            cout << "Total matches: " << count << endl;
        }

        // Option 5: View campus graph
        else if (choice == "5")
        {
            graph.displayGraph();
        }

        // Option 6: Display graph counts and degrees
        else if (choice == "6")
        {
            graph.displayCountsAndDegrees();
        }

        // Option 7: Find reachable buildings using BFS
        else if (choice == "7")
        {
            string startName;

            cout << "Enter starting building: ";
            getline(cin, startName);

            startName = trimInput(startName);

            if (startName.empty())
            {
                cout << "Building name cannot be empty."
                     << endl;
                continue;
            }

            graph.displayReachable(startName);
        }

        // Option 8: Find shortest path using BFS
        else if (choice == "8")
        {
            string startName;
            string destName;

            cout << "Enter starting building: ";
            getline(cin, startName);

            startName = trimInput(startName);

            if (startName.empty())
            {
                cout << "Starting building cannot be empty."
                     << endl;
                continue;
            }

            cout << "Enter destination building: ";
            getline(cin, destName);

            destName = trimInput(destName);

            if (destName.empty())
            {
                cout << "Destination building cannot be empty."
                     << endl;
                continue;
            }

            graph.displayShortestPath(startName, destName);
        }

        // Member C - Department Tree Management

        // Option 9: Add department
        else if (choice == "9")
        {
            string departmentName;
            string parentName;

            cout << "Enter department name: ";
            getline(cin, departmentName);

            departmentName = trimInput(departmentName);

            if (departmentName.empty())
            {
                cout << "Department name cannot be empty."
                     << endl;
                continue;
            }

            // Only request a parent if the tree is not empty
            if (!departmentTree.isEmpty())
            {
                cout << "Enter parent department: ";
                getline(cin, parentName);

                parentName = trimInput(parentName);

                if (parentName.empty())
                {
                    cout << "Parent department cannot be empty."
                         << endl;
                    continue;
                }
            }

            departmentTree.addDepartment(
                departmentName, parentName
            );
        }

        // Option 10: Search department
        else if (choice == "10")
        {
            string departmentName;

            cout << "Enter department name to search: ";
            getline(cin, departmentName);

            departmentName = trimInput(departmentName);

            if (departmentName.empty())
            {
                cout << "Department name cannot be empty."
                     << endl;
                continue;
            }

            departmentTree.searchDepartment(departmentName);
        }

        // Option 11: Display department hierarchy
        else if (choice == "11")
        {
            departmentTree.displayHierarchy();
        }

        // Option 12: Preorder traversal
        else if (choice == "12")
        {
            departmentTree.displayPreorder();
        }

        // Option 13: Postorder traversal
        else if (choice == "13")
        {
            departmentTree.displayPostorder();
        }

        // Option 14: Level-order traversal
        else if (choice == "14")
        {
            departmentTree.displayLevelOrder();
        }

        // Option 15: Department statistics
        else if (choice == "15")
        {
            departmentTree.displayStatistics();
        }

        // Option 16: Facility category report
        else if (choice == "16")
        {
            cout << "\nFACILITY CATEGORY REPORT" << endl;

            if (acceptedFacilities.empty())
            {
                cout << "No facilities are available."
                     << endl;

                cout << "Total Facilities: 0" << endl;
            }
            else
            {
                vector<string> categories;

                // Collect unique categories in file order
                for (const Facility& facility : acceptedFacilities)
                {
                    string category = facility.getCategory();
                    bool alreadyExists = false;

                    for (const string& existing : categories)
                    {
                        if (normalizeText(existing) ==
                            normalizeText(category))
                        {
                            alreadyExists = true;
                            break;
                        }
                    }

                    if (!alreadyExists)
                    {
                        categories.push_back(category);
                    }
                }

                // Count facilities in each category
                for (const string& category : categories)
                {
                    int count = 0;

                    for (const Facility& facility : acceptedFacilities)
                    {
                        if (normalizeText(facility.getCategory()) ==
                            normalizeText(category))
                        {
                            count++;
                        }
                    }

                    double percentage =
                        (static_cast<double>(count) /
                         acceptedFacilities.size()) * 100.0;

                    cout << "\nCategory: "
                         << category << endl;

                    cout << "Count: "
                         << count << endl;

                    cout << "Percentage: "
                         << fixed << setprecision(1)
                         << percentage << "%"
                         << defaultfloat << endl;
                }

                cout << "\nTotal Facilities: "
                     << acceptedFacilities.size() << endl;
            }
        }

        // Option 17: Graph connectivity report
        else if (choice == "17")
        {
            graph.displayConnectivityReport();
        }

        // Option 18: Exit
        else if (choice == "18")
        {
            cout << "Exiting Campus Management System."
                 << endl;
        }

        // Invalid menu choice
        else
        {
            cout << "Invalid choice. Please enter a number "
                 << "from 1 to 18." << endl;
        }

    } while (choice != "18");

    return 0;
}
