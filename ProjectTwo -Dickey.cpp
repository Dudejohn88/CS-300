//============================================================================
// Name        : ProjectTwo.cpp
// Author      : Johnathan Alan Dickey
// Version     : 1.0
// Description : CS 300 Project Two - ABCU Advising Assistance Program
//============================================================================

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <algorithm>
#include <cctype>

using namespace std;

// Course object
struct Course {
    string courseNumber;
    string courseTitle;
    vector<string> prerequisites;

    Course() {}
    Course(string number, string title) : courseNumber(number), courseTitle(title) {}
};

// BST Node
struct Node {
    Course course;
    Node* left;
    Node* right;

    Node(Course c) : course(c), left(nullptr), right(nullptr) {}
};

// Binary Search Tree
class BinarySearchTree {
private:
    Node* root;

    void addNode(Node* node, Course course) {
        if (course.courseNumber < node->course.courseNumber) {
            if (node->left == nullptr) {
                node->left = new Node(course);
            } else {
                addNode(node->left, course);
            }
        } else if (course.courseNumber > node->course.courseNumber) {
            if (node->right == nullptr) {
                node->right = new Node(course);
            } else {
                addNode(node->right, course);
            }
        } else {
            // Duplicate course number - replace existing entry
            node->course = course;
        }
    }

    void inOrder(Node* node) {
        if (node != nullptr) {
            inOrder(node->left);
            cout << node->course.courseNumber << ", " << node->course.courseTitle << endl;
            inOrder(node->right);
        }
    }

    Node* searchNode(Node* node, string courseNumber) {
        if (node == nullptr) return nullptr;
        if (courseNumber == node->course.courseNumber) return node;
        if (courseNumber < node->course.courseNumber) return searchNode(node->left, courseNumber);
        return searchNode(node->right, courseNumber);
    }

    void destroyTree(Node* node) {
        if (node != nullptr) {
            destroyTree(node->left);
            destroyTree(node->right);
            delete node;
        }
    }

public:
    BinarySearchTree() : root(nullptr) {}

    ~BinarySearchTree() {
        destroyTree(root);
    }

    void Insert(Course course) {
        if (root == nullptr) {
            root = new Node(course);
        } else {
            addNode(root, course);
        }
    }

    void PrintAll() {
        inOrder(root);
    }

    Course Search(string courseNumber) {
        // Make search case-insensitive by converting to upper
        string upperNumber = courseNumber;
        transform(upperNumber.begin(), upperNumber.end(), upperNumber.begin(), ::toupper);

        Node* result = searchNode(root, upperNumber);
        if (result != nullptr) {
            return result->course;
        }
        return Course(); // empty course
    }

    bool IsEmpty() {
        return root == nullptr;
    }
};

// Helper to trim whitespace
string trim(const string& str) {
    size_t first = str.find_first_not_of(" \t\r\n");
    if (first == string::npos) return "";
    size_t last = str.find_last_not_of(" \t\r\n");
    return str.substr(first, (last - first + 1));
}

// Load courses from CSV file into BST
bool loadCourses(string filename, BinarySearchTree* bst) {
    ifstream file(filename);
    if (!file.is_open()) {
        cout << "Error: Could not open file " << filename << endl;
        return false;
    }

    string line;
    int count = 0;
    while (getline(file, line)) {
        if (trim(line).empty()) continue;

        stringstream ss(line);
        string token;
        vector<string> tokens;

        while (getline(ss, token, ',')) {
            tokens.push_back(trim(token));
        }

        // Need at least course number and title
        if (tokens.size() < 2 || tokens[0].empty() || tokens[1].empty()) {
            cout << "Error: Invalid line format skipped: " << line << endl;
            continue;
        }

        Course course;
        course.courseNumber = tokens[0];
        // Convert course number to upper for consistent storage
        transform(course.courseNumber.begin(), course.courseNumber.end(), course.courseNumber.begin(), ::toupper);
        course.courseTitle = tokens[1];

        // Remaining tokens are prerequisites (skip empty ones)
        for (size_t i = 2; i < tokens.size(); i++) {
            if (!tokens[i].empty()) {
                string prereq = tokens[i];
                transform(prereq.begin(), prereq.end(), prereq.begin(), ::toupper);
                course.prerequisites.push_back(prereq);
            }
        }

        bst->Insert(course);
        count++;
    }

    file.close();
    cout << count << " courses loaded." << endl;
    return true;
}

// Print a single course with prerequisite titles
void printCourse(BinarySearchTree* bst, string courseNumber) {
    Course course = bst->Search(courseNumber);
    if (course.courseNumber.empty()) {
        cout << "Course not found." << endl;
        return;
    }

    cout << course.courseNumber << ", " << course.courseTitle << endl;
    if (course.prerequisites.empty()) {
        cout << "Prerequisites: None" << endl;
    } else {
        cout << "Prerequisites: ";
        for (size_t i = 0; i < course.prerequisites.size(); i++) {
            Course prereq = bst->Search(course.prerequisites[i]);
            if (!prereq.courseNumber.empty()) {
                cout << prereq.courseNumber << ", " << prereq.courseTitle;
            } else {
                cout << course.prerequisites[i] << " (Invalid)";
            }
            if (i < course.prerequisites.size() - 1) cout << " | ";
        }
        cout << endl;
    }
}

// Display menu
void displayMenu() {
    cout << endl;
    cout << "1. Load Data Structure." << endl;
    cout << "2. Print Course List." << endl;
    cout << "3. Print Course." << endl;
    cout << "9. Exit" << endl;
    cout << endl;
    cout << "What would you like to do? ";
}

int main() {
    BinarySearchTree* bst = new BinarySearchTree();
    bool dataLoaded = false;
    int choice = 0;

    cout << "Welcome to the course planner." << endl;

    while (choice != 9) {
        displayMenu();
        cin >> choice;

        // Clear any leftover input
        cin.clear();
        cin.ignore(10000, '\n');

        switch (choice) {
        case 1: {
            string filename;
            cout << "Enter the file name: ";
            getline(cin, filename);
            filename = trim(filename);
            if (filename.empty()) {
                cout << "Error: No file name entered." << endl;
            } else {
                dataLoaded = loadCourses(filename, bst);
            }
            break;
        }
        case 2: {
            if (!dataLoaded || bst->IsEmpty()) {
                cout << "Please load the data structure first." << endl;
            } else {
                cout << "Here is a sample schedule:" << endl;
                bst->PrintAll();
            }
            break;
        }
        case 3: {
            if (!dataLoaded || bst->IsEmpty()) {
                cout << "Please load the data structure first." << endl;
            } else {
                string courseNumber;
                cout << "What course do you want to know about? ";
                getline(cin, courseNumber);
                courseNumber = trim(courseNumber);
                if (courseNumber.empty()) {
                    cout << "Error: No course number entered." << endl;
                } else {
                    printCourse(bst, courseNumber);
                }
            }
            break;
        }
        case 9:
            cout << "Thank you for using the course planner!" << endl;
            break;
        default:
            cout << choice << " is not a valid option." << endl;
            break;
        }
    }

    delete bst;
    return 0;
}
