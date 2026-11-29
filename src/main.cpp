#include <iostream>
#include <iomanip>
#include <vector>
#include <string>

#include "../include/BuildingLoad
// main.cpp
// Smart Campus Navigation and Facility Analytics System
// Shared integration of facility, graph, and department modules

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

int main(int argc, char* argv[])
{
    // Optional data directory argument
    string dataDir = "data";

    if (argc > 1)
    {
        dataDir = argv[1];
    }

    // Remove trailing slash if present
    if (!dataDir.empty() &&
        (dataDir.back() == '/' || dataDir.back() == '\\'))
    {
        dataDir.pop_back();
    }

    // Load buildings
    vector<string> buildings =
        loadBuildings(dataDir + "/buildings.txt");

    // Build campus graph
    CampusGraph graph;

    for (const string& name : buildings)
    {
        graph.addBuilding(name);
    }

    // Load connections
    loadConnections(dataDir + "/connections.txt", graph);

    // Create facility hash table
    HashTable facilities;

    vector<Facility> acceptedFacilities;

    // Load facilities
    loadFacilities(
        dataDir + "/facilities.txt",
        buildings,
        facilities,
        acceptedFacilities
    );

    // Load department tree
    DepartmentTree departmentTree;

    departmentTree.loadFromFile(
        dataDir + "/departments.txt"
    );

    string choice;

    do
    {
        // Display the main menu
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

        // Read menu choice and handle input failure
        if (!getline(cin, choice))
        {
            if (cin.eof() || cin.bad())
            {
                break;
            }

            cin.clear();
            string discarded;
            getline(cin, discarded);

            cout << "Invalid input. Please try again." << endl;
            continue;
        }

        // Remove surrounding whitespace from menu choice
        size_t first = choice.find_first_not_of(" \t\r\n");

        if (first == string::npos)
        {
            choice = "";
        }
        else
        {
            size_t last = choice.find_last_not_of(" \t\r\n");
            choice = choice.substr(first, last - first + 1);
        }

        // Option 1: View all facilities
        if (choice == "1")
        {
            cout << "\nAll Facilities:" << endl;

            if (acceptedFacilities.empty())
            {
                cout << "No facilities are available." << endl;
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

            userID = normalizeFacilityID(userID);

            if (!isValidFacilityID(userID))
            {
                cout << "Invalid facility ID format." << endl;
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

            if (searchName.find_first_not_of(" \t\r\n")
                == string::npos)
            {
                cout << "Facility name cannot be empty." << endl;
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

            if (searchCategory.find_first_not_of(" \t\r\n")
                == string::npos)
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

            if (startName.find_first_not_of(" \t\r\n")
                == string::npos)
            {
                cout << "Building name cannot be empty." << endl;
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

            if (startName.find_first_not_of(" \t\r\n")
                == string::npos)
            {
                cout << "Starting building cannot be empty."
                     << endl;
                continue;
            }

            cout << "Enter destination building: ";
            getline(cin, destName);

            if (destName.find_first_not_of(" \t\r\n")
                == string::npos)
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

            if (departmentName.find_first_not_of(" \t\r\n")
                == string::npos)
            {
                cout << "Department name cannot be empty."
                     << endl;
                continue;
            }

            // An empty tree does not require a parent
            if (!departmentTree.isEmpty())
            {
                cout << "Enter parent department: ";
                getline(cin, parentName);

                if (parentName.find_first_not_of(" \t\r\n")
                    == string::npos)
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
                cout << "No facilities are available." << endl;
                cout << "Total Facilities: 0" << endl;
            }
            else
            {
                vector<string> categories;

                // Collect unique categories in insertion order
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

                // Display counts and percentages
                for (const string& category : categories)
                {
                    int count = 0;

                    cout << "\nCategory: " << category << endl;

                    for (const Facility& facility : acceptedFacilities)
                    {
                        if (normalizeText(facility.getCategory()) ==
                            normalizeText(category))
                        {
                            facility.display();
                            count++;
                        }
                    }

                    double percentage =
                        (static_cast<double>(count) /
                         acceptedFacilities.size()) * 100.0;

                    cout << "Total in category: "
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

        // Handle invalid menu choices
        else
        {
            cout << "Invalid choice. Please enter a number "
                 << "from 1 to 18." << endl;
        }

    } while (choice != "18");

    return 0;
}
er.h"
#include "../include/FacilityLoader.h"
#include "../include/HashTable.h"
#include "../include/CampusGraph.h"
#include "../include/ConnectionLoader.h"
#include "../include/DepartmentTree.h"

using namespace std;

int main(int argc, char* argv[])
{
    // Optional data directory argument
    string dataDir = "data";

    if (argc > 1)
    {
        dataDir = argv[1];
    }

    // Remove trailing slash if present
    if (!dataDir.empty() &&
        (dataDir.back() == '/' || dataDir.back() == '\\'))
    {
        dataDir.pop_back();
    }

    // Load buildings
    vector<string> buildings =
        loadBuildings(dataDir + "/buildings.txt");

    // Build campus graph and load connections
    CampusGraph graph;

    for (const string& name : buildings)
    {
        graph.addBuilding(name);
    }

    loadConnections(dataDir + "/connections.txt", graph);

    // Create hash table
    HashTable facilities;

    vector<Facility> acceptedFacilities;

    // Load facilities
    loadFacilities(
        dataDir + "/facilities.txt",
        buildings,
        facilities,
        acceptedFacilities
    );

    // Load department tree
    DepartmentTree departmentTree;

    departmentTree.loadFromFile(dataDir + "/departments.txt");

    string choice;

    do
    {
        cout << "\nCAMPUS MANAGEMENT SYSTEM\n" << endl;

        cout << "FACILITY MANAGEMENT" << endl;
        cout << "1. View all facilities" << endl;
        cout << "2. Search facility by ID" << endl;
        cout << "3. Search facility by name" << endl;
        cout << "4. Search facilities by category" << endl;
        cout << "5. Display category report" << endl;

        cout << "\nCAMPUS GRAPH" << endl;
        cout << "6. View campus graph" << endl;
        cout << "7. Display graph counts and degrees" << endl;
        cout << "8. Find reachable buildings (BFS)" << endl;

        cout << "\nDEPARTMENT TREE" << endl;
        cout << "9. Add department" << endl;
        cout << "10. Search department" << endl;
        cout << "11. Display department hierarchy" << endl;
        cout << "12. Run preorder traversal" << endl;

	cout << "17. Graph connectivity report" <<endl;
	cout << "18. Find shortest path (BFS)" <<endl;

        cout << "13. Exit" << endl;
        cout << "\nEnter your choice: ";

        getline(cin, choice);

        // Option 1: View all facilities
        if (choice == "1")
        {
            cout << "\nAll Facilities:" << endl;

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

            userID = normalizeFacilityID(userID);

            if (!isValidFacilityID(userID))
            {
                cout << "Invalid facility ID format." << endl;
            }
            else
            {
                const Facility* result = facilities.search(userID);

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
            bool found = false;
            int count = 0;

            cout << "Enter facility name: ";
            getline(cin, searchName);

            for (const Facility &facility : acceptedFacilities)
            {
                if (normalizeText(facility.getName()) ==
                    normalizeText(searchName))
                {
                    facility.display();
                    found = true;
                    count ++;
                }
            }

            cout << "Total matches: " << count << endl;

            if (!found)
            {
                cout << "No facilities found with that name." << endl;
            }
        }

        // Option 4: Search facilities by category
        else if (choice == "4")
        {
            string searchCategory;
            bool found = false;
            int count = 0;

            cout << "Enter facility category: ";
            getline(cin, searchCategory);

            for (const Facility &facility : acceptedFacilities)
            {
                if (normalizeText(facility.getCategory()) ==
                    normalizeText(searchCategory))
                {
                    facility.display();
                    found = true;
                    count ++;
                }
            }

            cout << "Total matches: " << count << endl;
            
            if (!found)
            {
                cout << "No facilities found in that category." << endl;
            }
        }

        // Option 5: Display category report
        else if (choice == "5")
        {
            vector<string> categories;

            for (const Facility &facility : acceptedFacilities)
            {
                string category = facility.getCategory();
                bool alreadyExists = false;

                for (const string &existing : categories)
                {
                    if (normalizeText(existing) == normalizeText(category))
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

            cout << "\nFACILITY CATEGORY REPORT" << endl;
            if (acceptedFacilities.empty())
            {
                cout << "No facilities are available." << endl;
                cout << "Total Facilities: 0" << endl;
            }
            else
            {
                for (const string &category : categories)
                {
                    int count = 0;

                    cout << "\nCategory: " << category << endl;

                    for (const Facility &facility : acceptedFacilities)
                    {
                        if (normalizeText(facility.getCategory()) == normalizeText(category))
                        {
                            facility.display();
                            count++;
                        }
                    }

                    double percentage =
                        (static_cast<double>(count) / acceptedFacilities.size()) * 100;


                    cout << "Total in category: " << count << endl;
                    cout << "Percentage: " << fixed << setprecision(1) << percentage << "%" << defaultfloat << endl;
                }

                cout << "\nTotal Facilities: "
                     << acceptedFacilities.size() << endl;
            }
        }

        // Option 6: View campus graph
        else if (choice == "6")
        {
            graph.displayGraph();
        }

        // Option 7: Display graph counts and degrees
        else if (choice == "7")
        {
            graph.displayCountsAndDegrees();
        }

        // Option 8: Find reachable buildings using BFS
        else if (choice == "8")
        {
            string startName;

            cout << "Enter starting building: ";
            getline(cin, startName);

            graph.displayReachable(startName);
        }

	//option 17: Graph connectivity report
	else if (choice == "17")
        {
            graph.displayConnectivityReport();
        }

	//option 18: finding shortest path using BFS
	else if (choice == "18")
        {
            string startName;
            string destName;

            cout << "Enter starting building: ";
            getline(cin, startName);
            cout << "Enter destination building: ";
            getline(cin, destName);

            graph.displayShortestPath(startName, destName);
        }

        // Option 9: Add department
        else if (choice == "9")
        {
            string departmentName;
            string parentName;

            cout << "Enter department name: ";
            getline(cin, departmentName);

            if (!departmentTree.isEmpty())
            {
                cout << "Enter parent department: ";
                getline(cin, parentName);
            }

            if (departmentTree.addDepartment(
                    departmentName, parentName))
            {
                cout << "Department added successfully." << endl;
            }
            else
            {
                cout << "Could not add department." << endl;
            }
        }

        // Option 10: Search department
        else if (choice == "10")
        {
            string departmentName;

            cout << "Enter department name to search: ";
            getline(cin, departmentName);

            departmentTree.searchDepartment(departmentName);
        }

        // Option 11: Display department hierarchy
        else if (choice == "11")
        {
            departmentTree.displayHierarchy();
        }

        // Option 12: Run preorder traversal
        else if (choice == "12")
        {
            departmentTree.displayPreorder();
        }

        // Option 13: Exit
        else if (choice == "13")
        {
            cout << "Exiting Campus Management System." << endl;
        }

        // Invalid menu choice
        else
        {
            cout << "Invalid choice. Please enter a number from 1 to 13."
                 << endl;
        }

    } while (choice != "13");

    return 0;
}
