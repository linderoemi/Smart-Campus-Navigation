#include "Graph.h"
#include "HashTable.h"
#include "FacilityDatabase.h"
#include "DepartmentTree.h"

#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include <unordered_map>
#include <fstream>
#include <limits>
#include <algorithm>
#include <cctype>

using namespace std;

void displayMenu()
{
    cout << endl;
    cout << "==============================================================" << endl;
    cout << "    Smart Campus Navigation and Facility Analytics System " << endl;
    cout << "==============================================================" << endl;

    cout << endl;
    cout << "1. View All Facilities" << endl;
    cout << "2. Search Facility by ID" << endl;
    cout << "3. Search Facility by Name" << endl;
    cout << "4. Search Facility by Category" << endl;
    cout << "5. View Campus Graph" << endl;
    cout << "6. Display Graph Counts and Degrees" << endl;
    cout << "7. Find Reachable Buildings (BFS)" << endl;
    cout << "8. Find Shortest Path (BFS)" << endl;
    cout << "9. Add Department" << endl;
    cout << "10. Search Department" << endl;
    cout << "11. Display department hierarchy" << endl;
    cout << "12. Run preorder traversal" << endl;
    cout << "13. Run postorder traversal" << endl;
    cout << "14. Level-order traversal" << endl;
    cout << "15. Department statistics" << endl;
    cout << "16. Facility category report" << endl;
    cout << "17. Graph connectivity report" << endl;
    cout << "18. Exit" << endl;

    cout << endl;
    cout << "Enter Choice: ";
}


bool blankName(const string& name){
    return name.find_first_not_of(" \t\r\n\f\v") == string::npos;
}
int main(int argc, char* argv[]){

    Graph g;
    FacilityDatabase facilityDatabase;
    DepartmentTree departmentTree;


    if (argc > 2){
        cout << "Usage: " << argv[0] << " [data-directory]" << endl;
        return 1;
    }

    string dataDirectory = "data";
    if (argc == 2){
        dataDirectory = argv[1];
    }
    string bfilename = dataDirectory + "/buildings.txt";
    string cfilename = dataDirectory + "/connections.txt";
    string dfilename = dataDirectory + "/departments.txt";
    string ffilename = dataDirectory + "/facilities.txt";

    
    g.loadGraph(bfilename, cfilename);

    int facilitiesAccepted = 0, facilitiesRejected = 0;
    facilityDatabase.loadFromFile(ffilename, g.getBuildingNames(), facilitiesAccepted, facilitiesRejected);

    int departmentsAccepted = 0, departmentsRejected = 0;
    departmentTree.loadFromFile(dfilename, departmentsAccepted, departmentsRejected);
    cout << dfilename << ": " << departmentsAccepted << " accepted, "
         << departmentsRejected << " rejected" << endl;

    

    int choice = 0;
    string input;
    do
    {
        displayMenu();

        if (!getline(cin, input)){
            break;
        }
        stringstream menuInput(input);
        char extra;

        if (!(menuInput >> choice) || (menuInput >> extra) ||
            (choice<0) || (choice>18))
        {   
            cout << "Invalid choice. Please try again." << endl;
            choice = -1;
            continue;
        }

        if (choice == 1){
            //View All Facilities function
            facilityDatabase.displayAll();
        }
        else if (choice == 2){
            //Search Facility by ID function
            string ID;
            cout << "Enter facility ID: ";
            if (!getline(cin, ID)){
                break;
            }
            facilityDatabase.searchByID(ID);
        }
        else if (choice == 3){
            //Facility by name
            string name;
            cout << "Enter facility name: ";
            if (!getline(cin, name)){
                break;
            }
            facilityDatabase.searchByName(name);
        }
        else if (choice == 4){
            //Facility by category
            string category;
            cout << "Enter facility category: ";
            if (!getline(cin, category)){
                break;
            }
            facilityDatabase.searchByCategory(category);
        }
        else if (choice == 5){
            //View Campus Graph
            g.printGraph();
        }
        else if (choice == 6){
            //Display graph count and degrees
            g.degreeCount();
        }
        else if (choice == 7){
            //Find Reachable Buildings (BFS) function
            string startHere;
            cout << "Enter starting building: ";
            if (!getline(cin, startHere)){
                break;
            }
            if (blankName(startHere)){
                cout << "Error: Starting building cannot be empty." << endl;
                continue;
            }
            g.bfsReachable(startHere);
        }

        else if (choice == 8){
            //Find shortest path between 2 buildings
            string startHere;
            string endHere;
            cout << "Enter starting building: ";
            if (!getline(cin, startHere)){
                break;
            }
            if (blankName(startHere)){
                cout << "Error: Starting building cannot be empty." << endl;
                continue;
            }
            cout << "Enter destination building: ";
            if (!getline(cin, endHere)){
                break;
            }
            if (blankName(endHere)){
                cout << "Error: Destination building cannot be empty." << endl;
                continue;
            }
            g.bfsShortestPath(startHere, endHere);
        }

        else if (choice == 9){
            //Add Department function
            string department;
            string parent;
            cout << "Enter department name: ";
            if (!getline(cin, department)){
                break;
            }
            if (blankName(department)){
                cout << "Error: Department name cannot be empty." << endl;
                continue;
            }
            if (!departmentTree.isEmpty()){
                cout << "Enter parent department: ";
                if (!getline(cin, parent)){
                    break;
                }
                if (blankName(parent)){
                    cout << "Error: Parent department cannot be empty." << endl;
                    continue;
                }
            }
            if (!departmentTree.addDepartment(department, parent)){
                cout << "Error: Cannot add " << department
                     << ". Check for a duplicate name or unknown parent "
                     << parent << "." << endl;
            }
            else{
                cout << "Department added successfully." << endl;
            }

        }
        else if (choice == 10){
            //Search Department function
            string department;
            cout << "Enter department name: ";
            if (!getline(cin, department)){
                break;
            }
            if (blankName(department)){
                cout << "Error: Department name cannot be empty." << endl;
                continue;
            }
            departmentTree.searchDepartment(department);
        }
        else if (choice == 11){
            //Display department hierarchy function
            departmentTree.displayHierarchy();
        }
        else if (choice == 12){
            //Run preorder traversal function
            departmentTree.displayPreorder();
        }
        else if (choice == 13){
            //Run postorder traversal
            departmentTree.displayPostorder();
        }
        else if (choice == 14){
            //Run level-order traversal
            departmentTree.displayLevelOrder();
        }
        else if (choice == 15){
            //Department stats
            departmentTree.displayStatistics();
        }
        else if (choice == 16){
            //Facility report
            facilityDatabase.categoryReport();
        }
        else if (choice == 17){
            //Connectivity report
            g.connectivityReport();
        }
        
    } while (choice != 18 && choice != 0);

    if (choice == 18 || choice == 0){
        cout << "Exiting..." << endl;
    }




    return 0;

}
