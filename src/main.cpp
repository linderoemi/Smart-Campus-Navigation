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
    cout << "3. Search Facilitiy by Name" << endl;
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

int main(){

    Graph g;
    FacilityDatabase facilityDatabase;
    DepartmentTree departmentTree;


    string bfilename;
    string cfilename;
    string dfilename;
    string ffilename;

    cout << "Enter buildings file name (e.g., data/file.txt): " << endl;
    cin >> bfilename;
    cout << "Enter connections file name (e.g., data/file.txt): " << endl;
    cin >> cfilename;
    cout << "Enter departments file name (e.g., data/file.txt): " << endl;
    cin >> dfilename;
    cout << "Enter facilities file name (e.g., data/file.txt): "<< endl;
    cin >> ffilename;

    
    g.loadGraph(bfilename, cfilename);

    int facilitiesAccepted = 0, facilitiesRejected = 0;
    facilityDatabase.loadFromFile(ffilename, g.getBuildingNames(), facilitiesAccepted, facilitiesRejected);

    int departmentsAccepted = 0, departmentsRejected = 0;
    departmentTree.loadFromFile(dfilename, departmentsAccepted, departmentsRejected);

    

    int choice;
    do
    {
        displayMenu();

        cin >> choice;

        if ((choice<1) || (choice>18))
        {   
            cout << "Invalid choice. Please try again." << endl;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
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
            cin >> ID;
            facilityDatabase.searchByID(ID);
        }
        else if (choice == 3){
            //Facility by name
        }
        else if (choice == 4){
            //Facility by category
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
            getline(cin >> ws, startHere);
            g.bfsReachable(startHere);
        }

        else if (choice == 8){
            //Find shortest path between 2 buildings
            string startHere;
            string endHere;
            cout << "Enter starting building: ";
            getline(cin >> ws, startHere);
            cout << "Enter destination building: ";
            getline(cin >> ws, endHere);
            g.bfsShortestPath(startHere, endHere);
        }

        else if (choice == 9){
            //Add Department function
            string department;
            string parent;
            cout << "Enter department name: ";
            cin >> department;
            cout << "Enter parent department: ";
            cin >> parent;
            departmentTree.addDepartment(department, parent);

        }
        else if (choice == 10){
            //Search Department function
            string department;
            cout << "Enter department name: ";
            cin >> department;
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
        }
        else if (choice == 17){
            //Connectivity report
            g.connectivityReport();
        }
        
    } while (choice != 18);

    if (choice == 18){
        cout << "Exiting..." << endl;
    }




    return 0;

}