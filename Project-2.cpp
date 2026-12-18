#include <iostream>   // Provides console input and output functionality.
#include <fstream>    // Allows the program to read course data from a file.
#include <sstream>    // Splits each CSV line into individual fields.
#include <vector>     // Stores a variable-length list of prerequisites.
#include <string>     // Provides the string data type.
#include <algorithm>  // Provides functions such as transform for text conversion.
#include <limits>

using namespace std;

// Stores all information associated with one course.
//
// The course number is used as the key when courses are inserted into
// and searched for in the binary search tree. The prerequisite list
// stores the course numbers that must be completed before this course.
struct Course {
    string courseNumber;
    string courseTitle;
    vector<string> prerequisites;
};

// Represents one node in the binary search tree.
//
// Each node stores one Course object and pointers to its left and right
// child nodes. The left subtree contains courses with smaller course
// numbers, while the right subtree contains courses with greater than
// or equal course numbers.
struct Node {
    Course course;
    Node* left;
    Node* right;

    // Creates an empty node with no child nodes.
    Node() {
        left = nullptr;
        right = nullptr;
    }

    // Creates a node containing the supplied course.
    Node(Course aCourse) {
        course = aCourse;
        left = nullptr;
        right = nullptr;
    }
};

// Stores courses in a binary search tree so they can be searched and
// printed in sorted order by course number.
class BinarySearchTree {
private:
    Node* root;

    // Recursively inserts a course into the correct location.
    // If the new course number is smaller than the current node's
    // number, the course belongs in the left subtree. Otherwise, it
    // belongs in the right subtree. Recursion continues until an empty
    // child position is found.
    void addNode(Node* node, Course course) {

        if (course.courseNumber < node->course.courseNumber) {

            if (node->left == nullptr) {
                node->left = new Node(course);
            }
            else {
                addNode(node->left, course);
            }
        }
        else {

            if (node->right == nullptr) {
                node->right = new Node(course);
            }
            else {
                addNode(node->right, course);
            }
        }
    }
    // Performs an in-order traversal of the tree.
    // Visiting the left subtree, current node, and right subtree in
    // that order prints all courses alphabetically by course number.
    void inOrder(Node* node) {

        if (node == nullptr) {
            return;
        }

        inOrder(node->left);

        cout << node->course.courseNumber
            << ", "
            << node->course.courseTitle
            << endl;

        inOrder(node->right);
    }

public:
    // Creates an empty binary search tree.
    BinarySearchTree() {
        root = nullptr;
    }
    // Adds a course to the tree.
    // If the tree is empty, the course becomes the root node.
    // Otherwise, the private recursive insertion function locates the
    // proper position for the new course.
    void Insert(Course course) {

        if (root == nullptr) {
            root = new Node(course);
        }
        else {
            addNode(root, course);
        }
    }
    // Searches the tree for a course with the specified course number.
    // The search follows the same ordering rules used during insertion:
    // smaller values move left and larger values move right. An empty
    // Course object is returned if the requested course is not found.
    Course Search(string courseNumber) {

        Node* current = root;

        while (current != nullptr) {

            if (current->course.courseNumber == courseNumber) {
                return current->course;
            }

            if (courseNumber < current->course.courseNumber) {
                current = current->left;
            }
            else {
                current = current->right;
            }
        }

        return Course();
    }

    // Prints every course in sorted order by using an in-order traversal.
    void PrintCourseList() {
        inOrder(root);
    }
};

// Reads course information from a comma-separated values file.
// Each line is expected to contain a course number, course title, and
// zero or more prerequisite course numbers. The completed Course object
// is inserted into the binary search tree after the line is parsed.
void loadCourses(string fileName, BinarySearchTree& bst) {

    // Opens the file provided by the user.
    // If the file cannot be opened, an error message is displayed and
    // the function returns without changing the tree.
    ifstream file(fileName);

    if (!file.is_open()) {
        cout << "Error: Unable to open file." << endl;
        return;
    }

    string line;

    // Reads the file one line at a time.
    while (getline(file, line)) {

        if (line.empty()) {
            continue;
        }

        // Uses a stringstream to separate the line into comma-delimited fields
        stringstream ss(line);
        string token;

        Course course;

        // The first field is stored as the course number.
        getline(ss, token, ',');
        course.courseNumber = token;

        // The second field is stored as the course title.
        getline(ss, token, ',');
        course.courseTitle = token;

        // Any remaining fields are treated as prerequisite course numbers
        // and added to the course's prerequisite vector.
        while (getline(ss, token, ',')) {
            course.prerequisites.push_back(token);
        }

        // Inserts the completed course into the binary search tree.
        bst.Insert(course);
    }

    file.close();

    // Reports successful completion after all lines have been processed.
    cout << "Courses loaded successfully." << endl;
}

// Displays the title and prerequisites for one requested course.
// The user's course number is converted to uppercase before searching so
// that lowercase input, such as "cs210", can still match a stored course
// number such as "CS210"
void printCourseInfo(BinarySearchTree& bst, string courseNumber) {

    // Converts the requested course number to uppercase.
    transform(courseNumber.begin(),
        courseNumber.end(),
        courseNumber.begin(),
        ::toupper);
    
    // Searches the tree for the requested course.
    Course course = bst.Search(courseNumber);

    // An empty course number indicates that the course was not found.
    if (course.courseNumber.empty()) {
        cout << "Course not found." << endl;
        return;
    }

    // Displays the selected course's number and title.
    cout << endl;
    cout << course.courseNumber
        << ", "
        << course.courseTitle
        << endl;

    // If prerequisites exist, searches for and displays the details of
    // each prerequisite course. If no prerequisites exist, the program
    // displays "None".
    if (!course.prerequisites.empty()) {

        cout << "Prerequisites: ";

        for (size_t i = 0; i < course.prerequisites.size(); i++) {

            Course prereq =
                bst.Search(course.prerequisites[i]);

            cout << prereq.courseNumber
                << ", "
                << prereq.courseTitle;

            if (i < course.prerequisites.size() - 1) {
                cout << "; ";
            }
        }

        cout << endl;
    }
    else {
        cout << "Prerequisites: None" << endl;
    }
}

int main() {

    // Creates the binary search tree that will store all loaded courses.
    BinarySearchTree bst;

    // Stores user input for the data file and requested course number.
    string fileName;
    string courseNumber;

    // Stores the menu option selected by the user.
    int choice = 0;

    cout << "Welcome to the course planner." << endl;

    // Continues displaying the menu until the user selects option 9.
    while (choice != 9) {

        // Reads the user's menu selection and performs the corresponding
        // operation using a switch statement.
        // Option 1 loads course data into the binary search tree.
        // Option 2 prints all courses in sorted order.
        // Option 3 displays information for one course.
        // Option 9 exits the program.
        // Any other value produces an invalid-option message.
        cout << endl;
        cout << "  1. Load Data Structure" << endl;
        cout << "  2. Print Course List" << endl;
        cout << "  3. Print Course" << endl;
        cout << "  9. Exit" << endl;
        cout << endl;
        cout << "What would you like to do? ";

        if (!(cin >> choice)) {
            cout << "Invalid input detected." << endl;

            cin.clear();
            cin.ignore(1000, '\n');

            continue;
        }

        cout << "DEBUG: choice = " << choice << endl;

        switch (choice) {

        case 1:

            cout << "Enter file name: ";

            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            getline(cin, fileName);

            loadCourses(fileName, bst);
            break;

        case 2:

            cout << endl;
            cout << "Here is a sample schedule:" << endl;
            bst.PrintCourseList();
            break;

        case 3:

            cout << "What course do you want to know about? ";
            cin >> courseNumber;

            printCourseInfo(bst, courseNumber);
            break;

        case 9:

            cout << "Thank you for using the course planner!"
                << endl;
            break;

        default:

            cout << choice
                << " is not a valid option."
                << endl;
        }
    }

    return 0;
}
