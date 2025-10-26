/**
 * ProjectTwo.cpp
 * Sulav U
 * CS 300 - Project Two
 * Date: 10/19/2025
 *
 * Description:
 * This program serves as an advising assistance tool for the ABCU Computer Science department.
 * It allows users to load course data from a CSV file into a Binary Search Tree (BST).
 * Once loaded, users can display a complete, alphanumerically sorted list of all courses
 * or look up a specific course to view its title and prerequisites.
 *
 * 
 */

#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <sstream>    // For stringstream, used in parsing CSV lines
#include <algorithm>  // For transform, used to convert input to uppercase
#include <limits>     // For numeric_limits, used in input validation

// Use the standard namespace for brevity
using namespace std;

//============================================================================
// Course Struct
//============================================================================

/**
 * A structure to hold all information for a single course.
 */
struct Course {
    string courseNumber;
    string courseTitle;
    vector<string> prerequisites;

    /**
     * Default constructor.
     * Initializes courseNumber to an empty string, which is used
     * to check if a search operation was successful.
     */
    Course() {
        courseNumber = "";
    }

    /**
     * Parameterized constructor.
     *
     * @param num The course number (e.g., "CSCI100")
     * @param title The course title (e.g., "Introduction to Computer Science")
     */
    Course(string num, string title) {
        this->courseNumber = num;
        this->courseTitle = title;
    }
};

//============================================================================
// Binary Search Tree (BST)
//============================================================================

/**
 * Defines a structure for a node in the Binary Search Tree.
 */
struct Node {
    Course course;
    Node* left;
    Node* right;

    /**
     * Default constructor for a new node.
     *
     * @param aCourse The Course object to be stored in this node.
     */
    Node(Course aCourse) {
        course = aCourse;
        left = nullptr;
        right = nullptr;
    }
};

/**
 * Implements a Binary Search Tree data structure to store and manage Course objects.
 */
class BinarySearchTree {

private:
    Node* root;

    // Private helper methods for recursive operations
    void destroyTree(Node* node);
    Node* insertNode(Node* node, Course course);
    void inOrderTraversal(Node* node);
    Course searchNode(Node* node, string courseNumber);

public:
    BinarySearchTree();
    virtual ~BinarySearchTree();
    bool LoadCoursesFromFile(string csvPath);
    void PrintCourseList();
    Course Search(string courseNumber);
};

/**
 * Default constructor: initializes the BST with a null root.
 */
BinarySearchTree::BinarySearchTree() {
    root = nullptr;
}

/**
 * Destructor: frees all memory allocated for the tree nodes.
 */
BinarySearchTree::~BinarySearchTree() {
    destroyTree(root);
}

/**
 * Recursively destroys the subtree rooted at 'node'.
 * This is a helper for the destructor.
 *
 * @param node The root node of the subtree to destroy.
 */
void BinarySearchTree::destroyTree(Node* node) {
    if (node != nullptr) {
        destroyTree(node->left);
        destroyTree(node->right);
        delete node;
    }
}

/**
 * Loads course data from a specified CSV file into the BST.
 *
 * @param csvPath The path to the CSV file.
 * @return True if the file was loaded successfully, False otherwise.
 */
bool BinarySearchTree::LoadCoursesFromFile(string csvPath) {
    // Open the file
    ifstream file(csvPath);
    if (!file.is_open()) {
        cout << "Error: Could not open file '" << csvPath << "'." << endl;
        return false;
    }

    string line;
    // Read one line at a time
    while (getline(file, line)) {
        // Skip empty lines
        if (line.empty()) {
            continue;
        }

        stringstream ss(line);
        string token;
        vector<string> tokens;

        // Split the line by commas
        while (getline(ss, token, ',')) {
            tokens.push_back(token);
        }

        // A valid line must have at least a course number and title
        if (tokens.size() < 2) {
            cout << "Warning: Skipping malformed line: " << line << endl;
            continue;
        }

        // Create a new Course object
        Course newCourse(tokens[0], tokens[1]);

        // Add any prerequisites (fields 3 and beyond)
        for (size_t i = 2; i < tokens.size(); ++i) {
            if (!tokens[i].empty()) { // Ensure prerequisite isn't an empty string
                newCourse.prerequisites.push_back(tokens[i]);
            }
        }

        // Insert the new course into the BST
        this->root = insertNode(this->root, newCourse);
    }

    file.close();
    cout << "Data loaded successfully." << endl;
    return true;
}

/**
 * Private helper to recursively insert a new course into the tree.
 *
 * @param node The current node in the traversal.
 * @param course The Course object to insert.
 * @return The (potentially new) root of the subtree.
 */
Node* BinarySearchTree::insertNode(Node* node, Course course) {
    // If the subtree is empty, create a new node
    if (node == nullptr) {
        return new Node(course);
    }

    // Recurse down the tree
    if (course.courseNumber < node->course.courseNumber) {
        node->left = insertNode(node->left, course);
    } else {
        // Note: This implementation allows duplicates, placing them in the right subtree.
        node->right = insertNode(node->right, course);
    }

    return node;
}

/**
 * Public method to print the entire course list in alphanumeric order.
 * This starts the in-order traversal from the root.
 */
void BinarySearchTree::PrintCourseList() {
    if (root == nullptr) {
        cout << "Course list is empty. Please load data first." << endl;
        return;
    }
    // Call the recursive helper
    inOrderTraversal(root);
}

/**
 * Private helper to perform an in-order traversal (Left, Root, Right).
 * This inherently prints the courses in alphanumeric order by course number.
 *
 * @param node The current node in the traversal.
 */
void BinarySearchTree::inOrderTraversal(Node* node) {
    if (node != nullptr) {
        // Traverse left subtree
        inOrderTraversal(node->left);

        // Visit root (print course)
        cout << node->course.courseNumber << ", " << node->course.courseTitle << endl;

        // Traverse right subtree
        inOrderTraversal(node->right);
    }
}

/**
 * Public method to search for a specific course by its number.
 *
 * @param courseNumber The number of the course to find (e.g., "CSCI400").
 * @return A Course object. If found, it contains the course data.
 * If not found, it is a default Course object with an empty courseNumber.
 */
Course BinarySearchTree::Search(string courseNumber) {
    // Call the recursive helper
    return searchNode(root, courseNumber);
}

/**
 * Private helper to recursively search for a course by its number.
 *
 * @param node The current node in the search.
 * @param courseNumber The course number to find.
 * @return The matching Course object, or a default (empty) Course if not found.
 */
Course BinarySearchTree::searchNode(Node* node, string courseNumber) {
    // Base case: Reached a null pointer (course not found)
    if (node == nullptr) {
        return Course(); // Return a default/empty course
    }

    // Base case: Found the course
    if (node->course.courseNumber == courseNumber) {
        return node->course;
    }

    // Recurse left
    if (courseNumber < node->course.courseNumber) {
        return searchNode(node->left, courseNumber);
    }
    // Recurse right
    else {
        return searchNode(node->right, courseNumber);
    }
}


//============================================================================
// Main Function and Menu
//============================================================================

/**
 * Displays the main menu to the user.
 */
void displayMenu() {
    cout << endl;
    cout << "1. Load Data Structure." << endl;
    cout << "2. Print Course List." << endl;
    cout << "3. Print Course." << endl;
    cout << "9. Exit" << endl;
    cout << endl;
    cout << "What would you like to do? ";
}

/**
 * Converts a string to uppercase.
 *
 * @param s The string to convert.
 */
void toUpper(string& s) {
    transform(s.begin(), s.end(), s.begin(), ::toupper);
}

/**
 * Main function: Program entry point.
 */
int main() {
    // Create an instance of the Binary Search Tree
    BinarySearchTree* bst = new BinarySearchTree();

    bool dataLoaded = false; // Flag to track if data has been loaded
    int choice = 0;

    cout << "Welcome to the course planner." << endl;

    while (choice != 9) {
        displayMenu();
        cin >> choice;

        // Input validation: Check if input is a valid number
        if (cin.fail()) {
            cout << "Invalid input. Please enter a number." << endl;
            cin.clear(); // Clear error state
            // Discard the invalid input from the stream
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue; // Go back to the start of the loop
        }

        // Clear the input buffer after a successful numeric read
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (choice) {
            case 1: {
                // Load Data Structure
                string fileName;
                cout << "Enter the file name (e.g., ABCU_Advising_Program_Input.csv): ";
                getline(cin, fileName);

                // Clear any existing data before loading new data
                if (dataLoaded) {
                    delete bst; // Call destructor to free old tree
                    bst = new BinarySearchTree(); // Create a new, empty tree
                    dataLoaded = false; // Reset flag
                }

                // Attempt to load the file
                if (bst->LoadCoursesFromFile(fileName)) {
                    dataLoaded = true;
                }
                break;
            }
            case 2: {
                // Print Course List
                if (!dataLoaded) {
                    cout << "Please load data first (Option 1)." << endl;
                } else {
                    cout << "\nHere is a sample schedule:" << endl;
                    bst->PrintCourseList();
                }
                break;
            }
            case 3: {
                // Print Course
                if (!dataLoaded) {
                    cout << "Please load data first (Option 1)." << endl;
                } else {
                    string courseInput;
                    cout << "What course do you want to know about? ";
                    getline(cin, courseInput);

                    // Convert input to uppercase for case-insensitive search
                    toUpper(courseInput);

                    Course foundCourse = bst->Search(courseInput);

                    if (foundCourse.courseNumber.empty()) {
                        cout << "Course '" << courseInput << "' not found." << endl;
                    } else {
                        // Print course details
                        cout << foundCourse.courseNumber << ", " << foundCourse.courseTitle << endl;
                        cout << "Prerequisites: ";

                        if (foundCourse.prerequisites.empty()) {
                            cout << "None" << endl;
                        } else {
                            // Loop and print all prerequisites
                            for (size_t i = 0; i < foundCourse.prerequisites.size(); ++i) {
                                cout << foundCourse.prerequisites[i];
                                // Add a comma unless it's the last prerequisite
                                if (i < foundCourse.prerequisites.size() - 1) {
                                    cout << ", ";
                                }
                            }
                            cout << endl;
                        }
                    }
                }
                break;
            }
            case 9: {
                // Exit
                cout << "Thank you for using the course planner!" << endl;
                break;
            }
            default: {
                // Handle invalid menu numbers
                cout << choice << " is not a valid option." << endl;
                break;
            }
        }
    }

    // Clean up allocated memory
    delete bst;

    return 0;
}
