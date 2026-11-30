#include "DepartmentTree.h"

#include <iostream>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <cctype>
#include <queue>

using namespace std;

DepartmentTree::DepartmentTree() {
    root = nullptr;
}

DepartmentTree::~DepartmentTree() {
    deleteTree(root);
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


string DepartmentTree::trim(const string& value) const {
    size_t first = value.find_first_not_of(" \t\r\n");

    if (first == string::npos) {
        return "";
    }

    size_t last = value.find_last_not_of(" \t\r\n");

    return value.substr(first, last - first + 1);
}

string DepartmentTree::normalizeName(const string& name) const {
    string normalized = trim(name);

    transform(
        normalized.begin(),
        normalized.end(),
        normalized.begin(),
        [](unsigned char character) {
            return static_cast<char>(tolower(character));
        }
    );

    return normalized;
}

DepartmentNode* DepartmentTree::findDepartment(
    DepartmentNode* node,
    const string& name
) const {
    if (node == nullptr) {
        return nullptr;
    }

    if (normalizeName(node->name) == normalizeName(name)) {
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

bool DepartmentTree::loadFromFile(
    const string& filename,
    int& accepted,
    int& rejected
) {
    ifstream inputFile(filename);

    accepted = 0;
    rejected = 0;

    if (!inputFile.is_open()) {
        cout << "Error: Could not open file " << filename << endl;
        return false;
    }

    string line;

    while (getline(inputFile, line)) {
        line = trim(line);

        
        if (line.empty() || line[0] == '#') {
            continue;
        }

        string departmentName;
        string parentName;
        string extraField;

        stringstream lineStream(line);

        
        if (!getline(lineStream, departmentName, '|') ||
            !getline(lineStream, parentName, '|')) {
            rejected++;
            continue;
        }

        
        if (getline(lineStream, extraField, '|')) {
            rejected++;
            continue;
        }

        departmentName = trim(departmentName);
        parentName = trim(parentName);

        
        if (departmentName.empty() || parentName.empty()) {
            rejected++;
            continue;
        }

        
        if (findDepartment(root, departmentName) != nullptr) {
            rejected++;
            continue;
        }

        
        if (root == nullptr) {
            if (normalizeName(parentName) != "none") {
                rejected++;
                continue;
            }

            root = new DepartmentNode(departmentName, nullptr);
            accepted++;
            continue;
        }

    
        if (normalizeName(parentName) == "none") {
            rejected++;
            continue;
        }

        
        DepartmentNode* parentNode = findDepartment(root, parentName);

        
        if (parentNode == nullptr) {
            rejected++;
            continue;
        }

    
        DepartmentNode* newNode =
            new DepartmentNode(departmentName, parentNode);

        parentNode->children.push_back(newNode);

        accepted++;
    }

    inputFile.close();

    return true;
}

bool DepartmentTree::addDepartment(
    const string& name,
    const string& parentName
) {
    string departmentName = trim(name);
    string parentDepartment = trim(parentName);

    if (departmentName.empty()) {
        return false;
    }

    
    if (findDepartment(root, departmentName) != nullptr) {
        return false;
    }

    
    if (root == nullptr) {
        root = new DepartmentNode(departmentName, nullptr);
        return true;
    }

    
    if (parentDepartment.empty() ||
        normalizeName(parentDepartment) == "none") {
        return false;
    }

    DepartmentNode* parentNode =
        findDepartment(root, parentDepartment);

    if (parentNode == nullptr) {
        return false;
    }

    DepartmentNode* newNode =
        new DepartmentNode(departmentName, parentNode);

    parentNode->children.push_back(newNode);

    return true;
}


const DepartmentNode* DepartmentTree::searchDepartment(
    const string& name
) const {
    DepartmentNode* foundNode = findDepartment(root, name);

    if (foundNode == nullptr) {
        cout << "Department not found." << endl;
        return nullptr;
    }

    int depth = 0;
    DepartmentNode* current = foundNode;

    while (current->parent != nullptr) {
        depth++;
        current = current->parent;
    }

    cout << "Department Name: " << foundNode->name << endl;

    if (foundNode->parent == nullptr) {
        cout << "Parent Department: None" << endl;
    }
    else {
        cout << "Parent Department: "
             << foundNode->parent->name << endl;
    }

    cout << "Direct Child Count: "
         << foundNode->children.size() << endl;

    cout << "Depth: " << depth << endl;

    return foundNode;
}


void DepartmentTree::displayHierarchyHelper(
    DepartmentNode* node,
    int depth
) const {
    if (node == nullptr) {
        return;
    }

    for (int i = 0; i < depth; i++) {
        cout << "  ";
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

    cout << "Department Hierarchy:" << endl;
    displayHierarchyHelper(root, 0);
}


void DepartmentTree::preorderHelper(DepartmentNode* node) const {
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

    cout << "Postorder traversal:" << endl;
    postorderHelper(root);
}


void DepartmentTree::displayLevelOrder() const {
    if (root == nullptr) {
        cout << "The department tree is empty." << endl;
        return;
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

    int count = 1;

    for (DepartmentNode* child : node->children) {
        count += countDepartments(child);
    }

    return count;
}

int DepartmentTree::countLeaves(DepartmentNode* node) const {
    if (node == nullptr) {
        return 0;
    }

    if (node->children.empty()) {
        return 1;
    }

    int count = 0;

    for (DepartmentNode* child : node->children) {
        count += countLeaves(child);
    }

    return count;
}


int DepartmentTree::calculateHeight(DepartmentNode* node) const {
    if (node == nullptr) {
        return -1;
    }

    if (node->children.empty()) {
        return 0;
    }

    int maximumHeight = -1;

    for (DepartmentNode* child : node->children) {
        int childHeight = calculateHeight(child);

        if (childHeight > maximumHeight) {
            maximumHeight = childHeight;
        }
    }

    return maximumHeight + 1;
}


void DepartmentTree::displayStatistics() const {
    if (root == nullptr) {
        cout << "Department Statistics:" << endl;
        cout << "Total Departments: 0" << endl;
        cout << "Leaf Departments: 0" << endl;
        cout << "Tree Height: N/A" << endl;
        return;
    }

    cout << "Department Statistics:" << endl;

    cout << "Total Departments: "
         << countDepartments(root) << endl;

    cout << "Leaf Departments: "
         << countLeaves(root) << endl;

    cout << "Tree Height: "
         << calculateHeight(root) << endl;
}


bool DepartmentTree::isEmpty() const {
    return root == nullptr;
}
            

    









