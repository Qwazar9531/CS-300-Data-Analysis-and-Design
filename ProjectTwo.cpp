#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <algorithm>
#include <cctype>

using namespace std;

// Structure to store information for a single course.
struct Course {
    string courseNumber;
    string courseTitle;
    vector<string> prerequisites;
};

// Node structure for the binary search tree.
struct TreeNode {
    Course course;
    TreeNode* left;
    TreeNode* right;

    // Constructor initializes a node with course data.
    TreeNode(Course newCourse) {
        course = newCourse;
        left = nullptr;
        right = nullptr;
    }
};

// Binary search tree used to store and retrieve courses.
class BinarySearchTree {
private:
    TreeNode* root;
   // Recursively insert a course into the correct tree position.
    TreeNode* InsertNode(TreeNode* node, Course course) {

        // Create a new node when an empty position is reached.
        if (node == nullptr) {
            return new TreeNode(course);
        }

        // Smaller course numbers go into the left subtree.
        if (course.courseNumber < node->course.courseNumber) {
            node->left = InsertNode(node->left, course);
        }

        // Larger course numbers go into the right subtree.
        else if (course.courseNumber > node->course.courseNumber) {
            node->right = InsertNode(node->right, course);
        }

        // Return the current node to preserve the tree structure.
        return node;
    }
    // Recursively print courses in ascending alphanumeric order.
    void InOrderTraversal(TreeNode* node) {
        // Stop when an empty subtree is reached.
        if (node == nullptr) {
            return;
        }

        // Visit smaller course numbers first.
        InOrderTraversal(node->left);

        // Print the current course number and title.
        cout << node->course.courseNumber << ", "
             << node->course.courseTitle << endl;

        // Visit larger course numbers last.
        InOrderTraversal(node->right);
    }
    // Recursively delete all nodes to prevent memory leaks.
    void DestroyTree(TreeNode* node) {
        if (node == nullptr) {
            return;
        }

        DestroyTree(node->left);
        DestroyTree(node->right);
        delete node;
    }
    
    // Check prerequisites for every course in the tree.
    bool ValidateNode(TreeNode* node) {
        if (node == nullptr) {
            return true;
        }
    
     // Verify that every prerequisite exists in the tree.
        for (const string& prerequisite : node->course.prerequisites) {
            if (Search(prerequisite) == nullptr) {
                cout << "Error: Prerequisite " << prerequisite
                     << " for " << node->course.courseNumber
                     << " was not found." << endl;
                return false;
            }
        }

        // Check the left and right subtrees.
        if (!ValidateNode(node->left)) {
            return false;
        }

        if (!ValidateNode(node->right)) {
            return false;
        }

        return true;
    }
    
public:
    // Constructor initializes an empty tree.
    BinarySearchTree() {
        root = nullptr;
    }
    // Destructor releases all dynamically allocated tree nodes.
    ~BinarySearchTree() {
        DestroyTree(root);
    }
      // Remove all courses so a new file can be loaded.
    void Clear() {
        DestroyTree(root);
        root = nullptr;
    }
    
    // Insert a course into the tree.
    void Insert(Course course) {
        root = InsertNode(root, course);
    }
    // Validate all prerequisites after loading the course file.
    bool ValidatePrerequisites() {
        return ValidateNode(root);
    }
    // Search for a course by its course number.
    Course* Search(string courseNumber) {
        TreeNode* current = root;

        while (current != nullptr) {
            if (courseNumber == current->course.courseNumber) {
                return &(current->course);
            }
            else if (courseNumber < current->course.courseNumber) {
                current = current->left;
            }
            else {
                current = current->right;
            }
        }

        return nullptr;
    }
      // Print all courses in ascending alphanumeric order.
    void PrintCourseList() {
        if (root == nullptr) {
            cout << "No course information has been loaded." << endl;
            return;
        }

        cout << "Here is a sample schedule:" << endl;

        // Traverse the tree to print courses in sorted order.
        InOrderTraversal(root);
    }
};

// Remove leading and trailing whitespace from a string.
string Trim(const string& text) {
    size_t start = text.find_first_not_of(" \t\r\n");

    if (start == string::npos) {
        return "";
    }

    size_t end = text.find_last_not_of(" \t\r\n");

    return text.substr(start, end - start + 1);
}

// Open and load course information from a CSV file.
bool LoadCourses(const string& fileName, BinarySearchTree& tree) {

    ifstream file(fileName);

    // Check whether the file opened successfully.
    if (!file.is_open()) {
        cout << "Error: Unable to open course file." << endl;
        return false;
    }

    string line;
    int lineNumber = 0;

    // Clear any previously loaded course information.
    tree.Clear();

    // Read each line from the course data file.
    while (getline(file, line)) {
        lineNumber++;

        // Separate the comma-delimited fields.
        stringstream ss(line);
        string field;
        vector<string> fields;

        while (getline(ss, field, ',')) {
            fields.push_back(Trim(field));
        }

        // Every course must contain a course number and title.
        if (fields.size() < 2 ||
            fields[0].empty() || fields[1].empty()) {

            cout << "Error: Invalid course format on line "
                 << lineNumber << endl;

            tree.Clear();
            return false;
        }
           // Create a course object from the CSV fields.
        Course course;
        course.courseNumber = fields[0];
        course.courseTitle = fields[1];

        // Check for duplicate course numbers.
        if (tree.Search(course.courseNumber) != nullptr) {
            cout << "Error: Duplicate course number on line "
                 << lineNumber << endl;

            tree.Clear();
            return false;
        }

         // Store prerequisites, skipping empty CSV fields.
        for (size_t i = 2; i < fields.size(); i++) {

            if (!fields[i].empty()) {
                course.prerequisites.push_back(fields[i]);
            }

        }

        // Insert the completed course into the binary search tree.
        tree.Insert(course);
    }

     file.close();

    // Reject an empty course file.
    if (lineNumber == 0) {
        cout << "Error: Course file is empty." << endl;
        tree.Clear();
        return false;
    }

    // Verify that every prerequisite exists as a course.
    if (!tree.ValidatePrerequisites()) {
        tree.Clear();
        return false;
    }

    cout << "Courses loaded successfully." << endl;
    return true;
}

// Print information for a requested course and its prerequisites.
void PrintCourse(BinarySearchTree& tree, string courseNumber) {

    // Convert the course number to uppercase for searching.
    for (char& character : courseNumber) {
        character = toupper(static_cast<unsigned char>(character));
    }

    // Find the requested course in the binary search tree.
    Course* course = tree.Search(courseNumber);

    if (course == nullptr) {
        cout << "Course not found." << endl;
        return;
    }

    // Print the course number and title.
    cout << course->courseNumber << ", "
         << course->courseTitle << endl;

    // Check whether the course has prerequisites.
    if (course->prerequisites.empty()) {
        cout << "Prerequisites: None" << endl;
        return;
    }

    cout << "Prerequisites: ";

    // Print prerequisite course numbers and titles.
    for (size_t i = 0; i < course->prerequisites.size(); i++) {

        string prerequisiteNumber = course->prerequisites[i];
        Course* prerequisite = tree.Search(prerequisiteNumber);

        if (prerequisite != nullptr) {
            cout << prerequisite->courseNumber << ", "
                 << prerequisite->courseTitle;
        }

        // Separate multiple prerequisites with semicolons.
        if (i < course->prerequisites.size() - 1) {
            cout << "; ";
        }
    }

    cout << endl;
}

int main() {

    BinarySearchTree tree;
    bool dataLoaded = false;
    string menuInput;

    cout << "Welcome to the course planner." << endl;

    // Continue displaying the menu until the user exits.
    while (true) {

        cout << "\n1. Load Data Structure." << endl;
        cout << "2. Print Course List." << endl;
        cout << "3. Print Course." << endl;
        cout << "9. Exit" << endl;
        cout << "What would you like to do? ";

        getline(cin, menuInput);

        if (menuInput == "1") {

            // Ask for the CSV file name and load the course data.
            string fileName;
            cout << "Enter the course file name: ";
            getline(cin, fileName);

            dataLoaded = LoadCourses(fileName, tree);

        }
        else if (menuInput == "2") {

            // Require successful loading before printing the list.
            if (!dataLoaded) {
                cout << "Please load course data first." << endl;
            }
            else {
                tree.PrintCourseList();
            }

        }
        else if (menuInput == "3") {

            // Require successful loading before searching for a course.
            if (!dataLoaded) {
                cout << "Please load course data first." << endl;
            }
            else {
                string courseNumber;
                cout << "What course do you want to know about? ";
                getline(cin, courseNumber);

                PrintCourse(tree, Trim(courseNumber));
            }

        }
        else if (menuInput == "9") {

            cout << "Thank you for using the course planner!" << endl;
            break;

        }
        else {

            // Display an error for invalid menu selections.
            cout << menuInput << " is not a valid option." << endl;

        }
    }

    return 0;
}