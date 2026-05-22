/*
 * ============================================================
 *   STUDENT MANAGEMENT SYSTEM
 *   Console-based C++ application with file persistence
 * ============================================================
 */

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <iomanip>
#include <limits>
#include <algorithm>
#include <climits>

using namespace std;

// ─────────────────────────────────────────────
//  Data Model
// ─────────────────────────────────────────────
struct Student {
    int    id;
    string name;
    string course;
    int    age;
    double gpa;
};

// ─────────────────────────────────────────────
//  Constants
// ─────────────────────────────────────────────
const string DATA_FILE = "students.dat";
const string SEPARATOR = ",";   // CSV delimiter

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
    cout << "\n  Press Enter to continue...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
}

void printLine(char ch = '-', int width = 60) {
    cout << "  " << string(width, ch) << "\n";
}

void printHeader(const string& title) {
    clearScreen();
    printLine('=');
    cout << "  " << left << setw(58) << ("  STUDENT MANAGEMENT SYSTEM") << "\n";
    cout << "  " << left << setw(58) << ("  " + title) << "\n";
    printLine('=');
    cout << "\n";
}

// ─────────────────────────────────────────────
//  CSV serialisation / deserialisation
// ─────────────────────────────────────────────
string escape(const string& s) {
    // Wrap in quotes if the field contains a comma
    if (s.find(',') != string::npos)
        return "\"" + s + "\"";
    return s;
}

string studentToCSV(const Student& s) {
    ostringstream oss;
    oss << s.id        << SEPARATOR
        << escape(s.name)   << SEPARATOR
        << escape(s.course) << SEPARATOR
        << s.age       << SEPARATOR
        << fixed << setprecision(2) << s.gpa;
    return oss.str();
}

bool csvToStudent(const string& line, Student& s) {
    if (line.empty()) return false;
    istringstream iss(line);
    string token;
    vector<string> fields;

    bool inQuote = false;
    string field;
    for (char c : line) {
        if (c == '"') { inQuote = !inQuote; }
        else if (c == ',' && !inQuote) { fields.push_back(field); field.clear(); }
        else { field += c; }
    }
    fields.push_back(field);

    if (fields.size() < 5) return false;
    try {
        s.id     = stoi(fields[0]);
        s.name   = fields[1];
        s.course = fields[2];
        s.age    = stoi(fields[3]);
        s.gpa    = stod(fields[4]);
    } catch (...) { return false; }
    return true;
}

// ─────────────────────────────────────────────
//  File I/O
// ─────────────────────────────────────────────
vector<Student> loadAll() {
    vector<Student> students;
    ifstream file(DATA_FILE);
    if (!file.is_open()) return students;   // first run – no file yet

    string line;
    while (getline(file, line)) {
        Student s;
        if (csvToStudent(line, s))
            students.push_back(s);
    }
    return students;
}

bool saveAll(const vector<Student>& students) {
    ofstream file(DATA_FILE, ios::trunc);
    if (!file.is_open()) return false;
    for (const auto& s : students)
        file << studentToCSV(s) << "\n";
    return true;
}

// ─────────────────────────────────────────────
//  ID generation
// ─────────────────────────────────────────────
int nextID(const vector<Student>& students) {
    int maxID = 0;
    for (const auto& s : students)
        maxID = max(maxID, s.id);
    return maxID + 1;
}

// ─────────────────────────────────────────────
//  Display helpers
// ─────────────────────────────────────────────
void printTableHeader() {
    cout << "  " << left
         << setw(6)  << "ID"
         << setw(24) << "Name"
         << setw(18) << "Course"
         << setw(6)  << "Age"
         << setw(6)  << "GPA"
         << "\n";
    printLine('-');
}

void printStudentRow(const Student& s) {
    cout << "  " << left
         << setw(6)  << s.id
         << setw(24) << s.name
         << setw(18) << s.course
         << setw(6)  << s.age
         << fixed << setprecision(2) << setw(6) << s.gpa
         << "\n";
}

// ─────────────────────────────────────────────
//  Input helpers
// ─────────────────────────────────────────────
string readString(const string& prompt) {
    string val;
    cout << "  " << prompt;
    getline(cin, val);
    // trim leading/trailing spaces
    size_t start = val.find_first_not_of(" \t");
    size_t end   = val.find_last_not_of(" \t");
    return (start == string::npos) ? "" : val.substr(start, end - start + 1);
}

int readInt(const string& prompt, int minVal = 0, int maxVal = INT_MAX) {
    int val;
    while (true) {
        cout << "  " << prompt;
        if (cin >> val && val >= minVal && val <= maxVal) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return val;
        }
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "  [!] Invalid input. Please enter a number";
        if (maxVal != INT_MAX)
            cout << " between " << minVal << " and " << maxVal;
        cout << ".\n";
    }
}

double readDouble(const string& prompt, double minVal = 0.0, double maxVal = 4.0) {
    double val;
    while (true) {
        cout << "  " << prompt;
        if (cin >> val && val >= minVal && val <= maxVal) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return val;
        }
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "  [!] Invalid input. Enter a value between "
             << minVal << " and " << maxVal << ".\n";
    }
}

// ─────────────────────────────────────────────
//  CRUD operations
// ─────────────────────────────────────────────

// 1. ADD student
void addStudent() {
    printHeader("ADD NEW STUDENT");

    vector<Student> students = loadAll();

    Student s;
    s.id     = nextID(students);
    s.name   = readString("Full Name   : ");
    if (s.name.empty()) { cout << "  [!] Name cannot be empty.\n"; pauseScreen(); return; }
    s.course = readString("Course      : ");
    if (s.course.empty()) { cout << "  [!] Course cannot be empty.\n"; pauseScreen(); return; }
    s.age    = readInt("Age         : ", 5, 100);
    s.gpa    = readDouble("GPA (0-4.0) : ", 0.0, 4.0);

    students.push_back(s);

    if (saveAll(students))
        cout << "\n  [✓] Student added successfully! Assigned ID: " << s.id << "\n";
    else
        cout << "\n  [✗] Error saving record.\n";

    pauseScreen();
}

// 2. DISPLAY all students
void displayAllStudents() {
    printHeader("ALL STUDENT RECORDS");

    vector<Student> students = loadAll();
    if (students.empty()) {
        cout << "  No student records found.\n";
        pauseScreen();
        return;
    }

    printTableHeader();
    for (const auto& s : students)
        printStudentRow(s);
    printLine('-');
    cout << "  Total records: " << students.size() << "\n";
    pauseScreen();
}

// 3. SEARCH student
void searchStudent() {
    printHeader("SEARCH STUDENT");

    cout << "  Search by:\n"
         << "    1. Student ID\n"
         << "    2. Name (partial match)\n\n";
    int choice = readInt("Choice [1-2]: ", 1, 2);

    vector<Student> students = loadAll();
    vector<Student> results;

    if (choice == 1) {
        int id = readInt("Enter Student ID: ", 1);
        for (const auto& s : students)
            if (s.id == id) results.push_back(s);
    } else {
        string keyword = readString("Enter Name     : ");
        transform(keyword.begin(), keyword.end(), keyword.begin(), ::tolower);
        for (const auto& s : students) {
            string nameLower = s.name;
            transform(nameLower.begin(), nameLower.end(), nameLower.begin(), ::tolower);
            if (nameLower.find(keyword) != string::npos)
                results.push_back(s);
        }
    }

    cout << "\n";
    if (results.empty()) {
        cout << "  No matching records found.\n";
    } else {
        printTableHeader();
        for (const auto& s : results)
            printStudentRow(s);
        printLine('-');
        cout << "  " << results.size() << " record(s) found.\n";
    }
    pauseScreen();
}

// 4. UPDATE student
void updateStudent() {
    printHeader("UPDATE STUDENT RECORD");

    int id = readInt("Enter Student ID to update: ", 1);
    vector<Student> students = loadAll();

    auto it = find_if(students.begin(), students.end(),
                      [id](const Student& s){ return s.id == id; });

    if (it == students.end()) {
        cout << "  [!] Student with ID " << id << " not found.\n";
        pauseScreen();
        return;
    }

    cout << "\n  Current record:\n";
    printTableHeader();
    printStudentRow(*it);
    cout << "\n  Enter new values (press Enter to keep current):\n\n";

    // Name
    cout << "  Name [" << it->name << "]: ";
    string newName; getline(cin, newName);
    if (!newName.empty()) it->name = newName;

    // Course
    cout << "  Course [" << it->course << "]: ";
    string newCourse; getline(cin, newCourse);
    if (!newCourse.empty()) it->course = newCourse;

    // Age
    cout << "  Age [" << it->age << "] (0 = keep): ";
    int newAge;
    if (cin >> newAge && newAge > 0 && newAge <= 100) it->age = newAge;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    // GPA
    cout << "  GPA [" << fixed << setprecision(2) << it->gpa << "] (-1 = keep): ";
    double newGpa;
    if (cin >> newGpa && newGpa >= 0.0 && newGpa <= 4.0) it->gpa = newGpa;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    if (saveAll(students))
        cout << "\n  [✓] Record updated successfully.\n";
    else
        cout << "\n  [✗] Error saving record.\n";

    pauseScreen();
}

// 5. DELETE student
void deleteStudent() {
    printHeader("DELETE STUDENT RECORD");

    int id = readInt("Enter Student ID to delete: ", 1);
    vector<Student> students = loadAll();

    auto it = find_if(students.begin(), students.end(),
                      [id](const Student& s){ return s.id == id; });

    if (it == students.end()) {
        cout << "  [!] Student with ID " << id << " not found.\n";
        pauseScreen();
        return;
    }

    cout << "\n  Record to delete:\n";
    printTableHeader();
    printStudentRow(*it);
    cout << "\n";

    string confirm = readString("Are you sure? (yes/no): ");
    if (confirm == "yes" || confirm == "y" || confirm == "YES" || confirm == "Y") {
        students.erase(it);
        if (saveAll(students))
            cout << "\n  [✓] Record deleted successfully.\n";
        else
            cout << "\n  [✗] Error saving changes.\n";
    } else {
        cout << "\n  [i] Deletion cancelled.\n";
    }
    pauseScreen();
}

// 6. DISPLAY sorted records
void displaySorted() {
    printHeader("SORTED STUDENT RECORDS");

    cout << "  Sort by:\n"
         << "    1. ID  (ascending)\n"
         << "    2. Name (A–Z)\n"
         << "    3. GPA  (highest first)\n"
         << "    4. Age  (ascending)\n\n";
    int choice = readInt("Choice [1-4]: ", 1, 4);

    vector<Student> students = loadAll();
    if (students.empty()) { cout << "  No records found.\n"; pauseScreen(); return; }

    switch (choice) {
        case 1: sort(students.begin(), students.end(), [](const Student& a, const Student& b){ return a.id < b.id; }); break;
        case 2: sort(students.begin(), students.end(), [](const Student& a, const Student& b){ return a.name < b.name; }); break;
        case 3: sort(students.begin(), students.end(), [](const Student& a, const Student& b){ return a.gpa > b.gpa; }); break;
        case 4: sort(students.begin(), students.end(), [](const Student& a, const Student& b){ return a.age < b.age; }); break;
    }

    cout << "\n";
    printTableHeader();
    for (const auto& s : students) printStudentRow(s);
    printLine('-');
    cout << "  Total: " << students.size() << " record(s).\n";
    pauseScreen();
}

// 7. STATISTICS
void showStatistics() {
    printHeader("STATISTICS");

    vector<Student> students = loadAll();
    if (students.empty()) { cout << "  No records available.\n"; pauseScreen(); return; }

    double totalGPA = 0, minGPA = 4.0, maxGPA = 0;
    int    totalAge = 0, minAge = 200,  maxAge = 0;
    string topStudent, bottomStudent;

    for (const auto& s : students) {
        totalGPA += s.gpa;
        totalAge += s.age;
        if (s.gpa > maxGPA) { maxGPA = s.gpa; topStudent    = s.name; }
        if (s.gpa < minGPA) { minGPA = s.gpa; bottomStudent = s.name; }
        if (s.age > maxAge) maxAge = s.age;
        if (s.age < minAge) minAge = s.age;
    }

    int n = (int)students.size();
    cout << fixed << setprecision(2);
    cout << "  Total Students      : " << n          << "\n";
    cout << "  Average GPA         : " << totalGPA/n << "\n";
    cout << "  Highest GPA         : " << maxGPA     << "  (" << topStudent    << ")\n";
    cout << "  Lowest  GPA         : " << minGPA     << "  (" << bottomStudent << ")\n";
    cout << "  Average Age         : " << (double)totalAge/n << "\n";
    cout << "  Age Range           : " << minAge << " – " << maxAge << "\n";
    pauseScreen();
}

// ─────────────────────────────────────────────
//  Main menu
// ─────────────────────────────────────────────
void showMenu() {
    printHeader("MAIN MENU");
    cout << "    1.  Add New Student\n"
         << "    2.  Display All Students\n"
         << "    3.  Search Student\n"
         << "    4.  Update Student Record\n"
         << "    5.  Delete Student Record\n"
         << "    6.  Display Sorted Records\n"
         << "    7.  Show Statistics\n"
         << "    0.  Exit\n\n";
    printLine('-');
}

int main() {
    int choice;
    do {
        showMenu();
        choice = readInt("  Select option [0-7]: ", 0, 7);
        switch (choice) {
            case 1: addStudent();       break;
            case 2: displayAllStudents(); break;
            case 3: searchStudent();    break;
            case 4: updateStudent();    break;
            case 5: deleteStudent();    break;
            case 6: displaySorted();    break;
            case 7: showStatistics();   break;
            case 0:
                printHeader("GOODBYE");
                cout << "  Thank you for using the Student Management System.\n\n";
                break;
            default: break;
        }
    } while (choice != 0);

    return 0;
}
