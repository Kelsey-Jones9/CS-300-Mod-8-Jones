// Kelsey Jones
// CS 300 - Project Two
// ABCU Advising Assistance Program

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <algorithm>
#include <set>
#include <cctype>

using namespace std;

struct Course {
    string courseNumber;
    string title;
    vector<string> prerequisites;
};

// Remove extra whitespace from input fields.
string trim(const string& value) {
    size_t first = value.find_first_not_of(" \t\r\n");
    if (first == string::npos) return "";
    return value.substr(first, value.find_last_not_of(" \t\r\n") - first + 1);
}

string uppercase(string value) {
    for (char& letter : value) {
        letter = static_cast<char>(toupper(static_cast<unsigned char>(letter)));
    }
    return value;
}

// Search the vector for a matching course number.
const Course* findCourse(const vector<Course>& courses, const string& number) {
    for (const Course& course : courses) {
        if (course.courseNumber == number) return &course;
    }
    return nullptr;
}

bool loadCourses(const string& fileName, vector<Course>& courses) {
    ifstream inputFile(fileName);
    if (!inputFile.is_open()) {
        cout << "Error: Unable to open the file.\n";
        return false;
    }

    // Use a temporary vector so a failed load does not erase existing data.
    vector<Course> newCourses;
    set<string> courseNumbers;
    string line;
    int lineNumber = 0;
    while (getline(inputFile, line)) {
        ++lineNumber;
        // The supplied CSV pads unused prerequisite columns with commas.
        line = trim(line);
        while (!line.empty() && line.back() == ',') {
            line.pop_back();
            line = trim(line);
        }
        if (line.empty()) {
            cout << "Error: Blank field on line " << lineNumber << ".\n";
            return false;
        }
        stringstream row(line);
        Course course;
        if (!getline(row, course.courseNumber, ',') ||
            !getline(row, course.title, ',')) {
            cout << "Error: Invalid course data on line " << lineNumber << ".\n";
            return false;
        }
        course.courseNumber = uppercase(trim(course.courseNumber));
        course.title = trim(course.title);
        if (course.courseNumber.empty() || course.title.empty() ||
            !courseNumbers.insert(course.courseNumber).second) {
            cout << "Error: Missing or duplicate course data on line " << lineNumber << ".\n";
            return false;
        }
        string prerequisite;
        while (getline(row, prerequisite, ',')) {
            prerequisite = uppercase(trim(prerequisite));
            if (prerequisite.empty()) {
                cout << "Error: Blank prerequisite on line " << lineNumber << ".\n";
                return false;
            }
            course.prerequisites.push_back(prerequisite);
        }
        newCourses.push_back(course);
    }
    if (inputFile.bad() || newCourses.empty()) {
        cout << "Error: No valid course data could be loaded.\n";
        return false;
    }

    // Check prerequisites after all courses have been read.
    for (const Course& course : newCourses) {
        for (const string& prerequisite : course.prerequisites) {
            if (courseNumbers.count(prerequisite) == 0) {
                cout << "Error: Missing prerequisite " << prerequisite << ".\n";
                return false;
            }
        }
    }
    courses.swap(newCourses);
    cout << "Course data loaded successfully.\n";
    return true;
}

// Merge two sorted halves to arrange courses by course number.
void mergeSort(vector<Course>& courses, size_t first, size_t last) {
    if (last - first < 2) return;
    size_t middle = first + (last - first) / 2;
    mergeSort(courses, first, middle);
    mergeSort(courses, middle, last);
    vector<Course> merged;
    size_t left = first, right = middle;
    while (left < middle && right < last) {
        if (courses[left].courseNumber <= courses[right].courseNumber)
            merged.push_back(courses[left++]);
        else
            merged.push_back(courses[right++]);
    }
    while (left < middle) merged.push_back(courses[left++]);
    while (right < last) merged.push_back(courses[right++]);
    for (size_t i = 0; i < merged.size(); ++i)
        courses[first + i] = merged[i];
}

void printCourseList(vector<Course>& courses) {
    mergeSort(courses, 0, courses.size());
    cout << "Here is a sample schedule:\n\n";
    for (const Course& course : courses) {
        cout << course.courseNumber << ", " << course.title << '\n';
    }
}

void printCourse(const vector<Course>& courses, const string& number) {
    const Course* course = findCourse(courses, uppercase(trim(number)));
    if (course == nullptr) {
        cout << "Error: Course not found.\n";
        return;
    }
    cout << course->courseNumber << ", " << course->title << '\n';
    cout << "Prerequisites:";
    if (course->prerequisites.empty()) {
        cout << " None\n";
    } else {
        cout << '\n';
        for (const string& number : course->prerequisites) {
            const Course* prerequisite = findCourse(courses, number);
            cout << number;
            if (prerequisite != nullptr) cout << ", " << prerequisite->title;
            cout << '\n';
        }
    }
}

int main() {
    vector<Course> courses;
    string choice;
    cout << "Welcome to the course planner.\n";
    while (true) {
        cout << "\n1. Load Data Structure.\n"
             << "2. Print Course List.\n"
             << "3. Print Course.\n"
             << "9. Exit\n"
             << "What would you like to do? ";
        if (!getline(cin, choice)) break;
        choice = trim(choice);
        if (choice == "9") break;
        if (choice == "1") {
            string fileName;
            cout << "Enter the course data file name: ";
            if (!getline(cin, fileName)) break;
            loadCourses(trim(fileName), courses);
        } else if (choice == "2" || choice == "3") {
            // Data must be loaded before either display option is available.
            if (courses.empty()) {
                cout << "Please load the course data first.\n";
            } else if (choice == "2") {
                printCourseList(courses);
            } else {
                string number;
                cout << "What course do you want to know about? ";
                if (!getline(cin, number)) break;
                printCourse(courses, number);
            }
        } else {
            cout << choice << " is not a valid option.\n";
        }
    }
    cout << "Thank you for using the course planner!\n";
    return 0;
}
