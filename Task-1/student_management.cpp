#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <limits>
#include <vector>
#include <algorithm>
using namespace std;

// ─────────────────────────────────────────────
//  Data Structure
// ─────────────────────────────────────────────
struct Student {
    int    id;
    string name;
    int    age;
    string course;
    float  cgpa;
};

const string FILE_NAME = "students.dat";

// ─────────────────────────────────────────────
//  Utility helpers
// ─────────────────────────────────────────────
void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void pauseScreen() {
    cout << "\nPress Enter to continue...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
}

void printHeader(const string& title) {
    cout << "\n======================================\n";
    cout << "   " << title << "\n";
    cout << "======================================\n";
}

void printStudentRow(const Student& s) {
    cout << left
         << setw(6)  << s.id
         << setw(20) << s.name
         << setw(5)  << s.age
         << setw(20) << s.course
         << setw(6)  << fixed << setprecision(2) << s.cgpa
         << "\n";
}

// ─────────────────────────────────────────────
//  File Operations
// ─────────────────────────────────────────────

// Returns true if a student with the given id exists in file
bool idExists(int id) {
    ifstream fin(FILE_NAME, ios::binary);
    if (!fin) return false;
    Student s;
    while (fin.read(reinterpret_cast<char*>(&s), sizeof(s))) {
        // name and course are std::string — handle via temp buffer
        // (See note: we use a text-based approach below for portability)
    }
    fin.close();
    return false;
}

// Write all students from a vector back to file
void writeAllToFile(const vector<Student>& students) {
    ofstream fout(FILE_NAME, ios::trunc);
    for (const auto& s : students) {
        fout << s.id << "\n"
             << s.name << "\n"
             << s.age << "\n"
             << s.course << "\n"
             << s.cgpa << "\n"
             << "---\n";
    }
    fout.close();
}

// Read all students from file into a vector
vector<Student> readAllFromFile() {
    vector<Student> students;
    ifstream fin(FILE_NAME);
    if (!fin) return students;

    Student s;
    string line;
    while (getline(fin, line)) {
        // line = id
        try { s.id = stoi(line); } catch (...) { continue; }
        if (!getline(fin, s.name))   break;
        if (!getline(fin, line))     break;
        try { s.age = stoi(line); }  catch (...) { break; }
        if (!getline(fin, s.course)) break;
        if (!getline(fin, line))     break;
        try { s.cgpa = stof(line); } catch (...) { break; }
        getline(fin, line); // consume "---"
        students.push_back(s);
    }
    fin.close();
    return students;
}

// ─────────────────────────────────────────────
//  CRUD Functions
// ─────────────────────────────────────────────

void addStudent() {
    printHeader("ADD NEW STUDENT");

    vector<Student> students = readAllFromFile();

    Student s;
    cout << "Enter Student ID   : ";
    cin  >> s.id;

    // Check duplicate ID
    for (const auto& ex : students) {
        if (ex.id == s.id) {
            cout << "ERROR: Student ID " << s.id << " already exists!\n";
            pauseScreen();
            return;
        }
    }

    cin.ignore();
    cout << "Enter Name         : ";
    getline(cin, s.name);
    cout << "Enter Age          : ";
    cin  >> s.age;
    cin.ignore();
    cout << "Enter Course       : ";
    getline(cin, s.course);
    cout << "Enter CGPA (0-10)  : ";
    cin  >> s.cgpa;

    students.push_back(s);
    writeAllToFile(students);

    cout << "\n✔ Student added successfully!\n";
    pauseScreen();
}

void displayAllStudents() {
    printHeader("ALL STUDENTS");

    vector<Student> students = readAllFromFile();

    if (students.empty()) {
        cout << "No student records found.\n";
        pauseScreen();
        return;
    }

    cout << left
         << setw(6)  << "ID"
         << setw(20) << "Name"
         << setw(5)  << "Age"
         << setw(20) << "Course"
         << setw(6)  << "CGPA"
         << "\n";
    cout << string(57, '-') << "\n";

    for (const auto& s : students)
        printStudentRow(s);

    cout << "\nTotal Records: " << students.size() << "\n";
    pauseScreen();
}

void searchStudent() {
    printHeader("SEARCH STUDENT");

    int id;
    cout << "Enter Student ID to search: ";
    cin  >> id;

    vector<Student> students = readAllFromFile();
    for (const auto& s : students) {
        if (s.id == id) {
            cout << "\n--- Student Found ---\n";
            cout << "ID     : " << s.id     << "\n";
            cout << "Name   : " << s.name   << "\n";
            cout << "Age    : " << s.age    << "\n";
            cout << "Course : " << s.course << "\n";
            cout << "CGPA   : " << fixed << setprecision(2) << s.cgpa << "\n";
            pauseScreen();
            return;
        }
    }

    cout << "Student with ID " << id << " not found.\n";
    pauseScreen();
}

void updateStudent() {
    printHeader("UPDATE STUDENT");

    int id;
    cout << "Enter Student ID to update: ";
    cin  >> id;

    vector<Student> students = readAllFromFile();
    for (auto& s : students) {
        if (s.id == id) {
            cin.ignore();
            cout << "Current Name [" << s.name << "]: ";
            string newName;
            getline(cin, newName);
            if (!newName.empty()) s.name = newName;

            cout << "Current Age [" << s.age << "]: ";
            string tmp; getline(cin, tmp);
            if (!tmp.empty()) try { s.age = stoi(tmp); } catch (...) {}

            cout << "Current Course [" << s.course << "]: ";
            string newCourse;
            getline(cin, newCourse);
            if (!newCourse.empty()) s.course = newCourse;

            cout << "Current CGPA [" << s.cgpa << "]: ";
            string tmpCgpa; getline(cin, tmpCgpa);
            if (!tmpCgpa.empty()) try { s.cgpa = stof(tmpCgpa); } catch (...) {}

            writeAllToFile(students);
            cout << "\n✔ Student updated successfully!\n";
            pauseScreen();
            return;
        }
    }

    cout << "Student with ID " << id << " not found.\n";
    pauseScreen();
}

void deleteStudent() {
    printHeader("DELETE STUDENT");

    int id;
    cout << "Enter Student ID to delete: ";
    cin  >> id;

    vector<Student> students = readAllFromFile();
    size_t before = students.size();

    students.erase(
        remove_if(students.begin(), students.end(),
                  [id](const Student& s) { return s.id == id; }),
        students.end()
    );

    if (students.size() == before) {
        cout << "Student with ID " << id << " not found.\n";
    } else {
        writeAllToFile(students);
        cout << "\n✔ Student deleted successfully!\n";
    }
    pauseScreen();
}

// ─────────────────────────────────────────────
//  Main Menu
// ─────────────────────────────────────────────
int main() {
    int choice;
    do {
        clearScreen();
        printHeader("STUDENT MANAGEMENT SYSTEM");
        cout << "  [1] Add Student\n";
        cout << "  [2] Display All Students\n";
        cout << "  [3] Search Student\n";
        cout << "  [4] Update Student\n";
        cout << "  [5] Delete Student\n";
        cout << "  [0] Exit\n";
        cout << "======================================\n";
        cout << "Enter choice: ";
        cin  >> choice;

        switch (choice) {
            case 1: addStudent();        break;
            case 2: displayAllStudents(); break;
            case 3: searchStudent();     break;
            case 4: updateStudent();     break;
            case 5: deleteStudent();     break;
            case 0: cout << "\nGoodbye!\n"; break;
            default: cout << "Invalid choice. Try again.\n"; pauseScreen();
        }
    } while (choice != 0);

    return 0;
}
