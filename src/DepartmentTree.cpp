#include "DepartmentTree.h"

#include <iostream>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <cctype>
#include <queue>

DepartmentTree::DepartmentTree(){
    root = nullptr;
}

void DepartmentTree::deleteTree(DepartmentNode* node) {
    if (node == nullptr) {
        return;
    }
    
    for (DepartmentNode* child : node->children) {
        deleteTree(child);
    }

    delete node;
}

DepartmentTree::~DepartmentTree() {
   deleteTree(root);
   root = nullptr;
}

DepartmentNode* DepartmentTree::findDepartment(
    DepartmentNode* node,
    const string& name) const {

    if (node == nullptr) {
        return nullptr;
    }
    
    if (normalizeName(node->name) == normalizeName(name)){
         return node;
    }

    for (DepartmentNode* child : node->children) {
         DepartmentNode* result = findDepartment(child, name);

         if (result != nullptr) {
             return result;
         }
    }
 return nullptr;
}

bool DepartmentTree::isEmpty() const {
  return root == nullptr;
}

string DepartmentTree::trim(const string& value) const {
    size_t first = value.find_first_not_of(" \t\r\n");

    if (first == string::npos) {
        return "";
    }   

    size_t last = value.find_last_not_of(" \t\r\n");
    
    return value.substr(first, last - first + 1);
}

string DepartmentTree::normalizeName(const string& name) const {
    
    string result = name;
    

    transform(result.begin(), result.end(), result.begin(),
        [](unsigned char character) {
            return static_cast<char>(tolower(character));
        });
   return result;
}

bool DepartmentTree::loadFromFile(
    const string& filename,
    int& accepted,
    int& rejected) {

    ifstream inputFile(filename);

    accepted = 0;
    rejected = 0;

    if (!inputFile.is_open()) {
        cout << "Error: Unable to open file: "
             << filename << endl;
        return false;
    }
    string line;
    int lineNumber = 0;

    while (getline(inputFile, line)) {
        lineNumber++;

        line = trim(line);

        if (line.empty() || line[0] =='#') {
            continue;
        }

        stringstream record(line);
        string departmentName;
        string parentName;
        string extraField;

        if (!getline(record, departmentName, '|') ||
            !getline(record, parentName, '|') ||
            getline(record, extraField, '|')) {
            cout << filename << ":" << lineNumber
                 << ": Invalid number of fields." << endl;
            rejected++;
            continue;
        }
        departmentName = trim(departmentName);
        parentName = trim(parentName);

        if (departmentName.empty() || parentName.empty()) {
            cout << filename << ":" << lineNumber 
                 << ": Empty department name or parent."
                 << endl;
            rejected++;
            continue;
        }
        if (findDepartment(root, departmentName) != nullptr) {
            cout << filename << ":" << lineNumber
                 << ": Duplicate department name: "
                 << departmentName << endl;
            rejected++;
            continue;
        }

        if (root == nullptr) {
            if (normalizeName(parentName) != "none") {
                cout << filename << ":" << lineNumber
                     << ": First department must have parent NONE."
                     << endl;
                rejected++;
                continue;
            }

            root = new DepartmentNode(departmentName, nullptr);
            accepted++;
            continue;
        }
        if (normalizeName(parentName) == "none") {
            cout << filename << ":" << lineNumber
                 << ": Only the root can have parent NONE."
                 << endl;
            rejected++;
            continue;
        }
        DepartmentNode* parent =
            findDepartment(root, parentName);
        if (parent == nullptr) {
            cout << filename << ":" << lineNumber
                 << ": Parent department not found: "
                 << parentName << endl;
            rejected++;
            continue;
        }

        DepartmentNode* newDepartment =
            new DepartmentNode(departmentName, parent);

        parent->children.push_back(newDepartment);
        accepted++;
    }
    inputFile.close();
    cout << "Department loading complete." << endl;
    cout << "Accepted records: " << accepted << endl;
    cout << "Rejected records: " << rejected <<endl;
    return true;
}
bool DepartmentTree::addDepartment(
    const string& name,
    const string& parentName) {

    string departmentName = trim(name);
    string parentDepartment = trim(parentName);

    if (departmentName.empty()) {
        cout << "Error: Department name cannot be empty."
             << endl;
        return false;
    }
    if (findDepartment(root, departmentName) != nullptr) {
       cout << "Error: Department already exists."
            << endl;
       return false;
    }

    if (root == nullptr) {
        root = new DepartmentNode(departmentName, nullptr);

        cout << "Root department added successfully."
             << endl;
        return true;
    }

    if (parentDepartment.empty()) {
        cout << "Error: Parent department is required."
             << endl;
        return false;
    }
    DepartmentNode* parent =
        findDepartment(root, parentDepartment);
    if (parent == nullptr) {
        cout << "Error: Parent department not found."
             << endl;
        return false;
    }

    DepartmentNode* newDepartment =
       new DepartmentNode(departmentName, parent);

    parent->children.push_back(newDepartment);

    cout << "Department added successfully." << endl;
    return true;
}
const DepartmentNode* DepartmentTree::searchDepartment(
    const string& name) const {

    DepartmentNode* department = findDepartment(root, name);

    if (department == nullptr) {
        cout << "Department not found." << endl;
        return nullptr;
    }
    string parentName;

    if (department->parent == nullptr) {
        parentName = "None";
    }
    else {
         parentName = department->parent->name;
    }

    int depth = 0;
    DepartmentNode* current = department;

    while (current->parent != nullptr) {
        depth++;
        current = current->parent;
    }

    cout << "\nDepartment Name: "
         << department->name << endl;

    cout << "Parent Department: "
         << parentName << endl;

    cout << "Direct Children: "
         << department->children.size() << endl;

    cout << "Depth: "
         << depth << endl;

    return department;
}
void DepartmentTree::displayHierarchyHelper(
    DepartmentNode* node,
    int depth) const {

    if (node == nullptr) {
         return;
    }

    for (int i = 0; i < depth; i++) {
        cout << "    ";
    }
    cout << node->name << endl;

    for (DepartmentNode* child : node->children) {
        displayHierarchyHelper(child, depth + 1);
    }
}

void DepartmentTree::displayHierarchy() const {

    if (root == nullptr) {
        cout << "The department tree is empty." << endl;
        return;
    }
    displayHierarchyHelper(root, 0);
}

void DepartmentTree:: preorderHelper(DepartmentNode* node) const {
    if (node == nullptr) {
        return;
    }

     cout << node->name << endl;

     for (DepartmentNode* child : node->children) {
         preorderHelper(child);
     }
}
void DepartmentTree::displayPreorder() const {
    if (root == nullptr) {
        cout << "The department tree is empty." << endl;
        return;
    }
    cout << "Preorder traversal:" << endl;
    preorderHelper(root);
}

void DepartmentTree::postorderHelper(DepartmentNode* node) const {
    if (node == nullptr) {
        return;
    }
    for (DepartmentNode* child : node->children) {
        postorderHelper(child);
    }

    cout << node->name << endl;
}
void DepartmentTree::displayPostorder() const {
    if (root == nullptr) {
        cout << "The department tree is empty." << endl;
        return;
    }
}

void DepartmentTree::displayPostorder() const {
    if (root == nullptr) {
        cout << "The department tree is empty." << endl;
        return;
    }

    cout << "Postorder traversal:" << endl;
    postorderHelper(root);
}

    cout << "Level-order traversal:" << endl;

    queue<DepartmentNode*> departmentQueue;
    departmentQueue.push(root);

    while (!departmentQueue.empty()) {
        DepartmentNode* current = departmentQueue.front();
        departmentQueue.pop();

        cout << current->name << endl;

        for (DepartmentNode* child : current->children) {
             departmentQueue.push(child);
        }
    }
}

int DepartmentTree::countDepartments(DepartmentNode* node) const {
    if (node == nullptr) {
        return 0;
    }

    int total = 1;
    for (DepartmentNode* child : node->children) {
         total += countDepartments(child);
    }
    return total;
}
int DepartmentTree::countLeaves(DepartmentNode* node) const {
    if (node == nullptr) {
        return 0;
    } 
    if (node->children.empty()) {
        return 1;
    }
    int total = 0;

    for (DepartmentNode* child : node->children) {
        total += countLeaves(child);
    }

    return total;
}

int DepartmentTree::calculateHeight(DepartmentNode* node) const {
    if (node == nullptr) {
       return -1;
    }
    int maxHeight = -1;

    for (DepartmentNode* child : node->children) {
         int childHeight = calculateHeight(child);

         if (childHeight > maxHeight) {
            maxHeight = childHeight;
         }
    }
    return maxHeight + 1;
}

void DepartmentTree::displayStatistics() const {
    cout << "Department Statistics:" << endl;

    if (root == nullptr) {
        cout << "Total Departments: 0" << endl;
        cout << "Leaf Departments: 0" << endl;
        cout << "Tree Height: N/A" << endl;
        return;
    }
    cout << "Total Departments: "
         << countDepartments(root) << endl;

    cout << "Leaf Departments: "
         << countLeaves(root) << endl;

    cout << "Tree Height: "
         << calculateHeight(root) << endl;
}

            

    









