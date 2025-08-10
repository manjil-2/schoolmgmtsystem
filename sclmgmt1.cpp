#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <algorithm>
#include <ctime>
#include <iomanip>
#include <limits>
#include <cstdlib>    // for exit()
#include <cstdio>     // for remove()

using namespace std;

// Student record structure

struct Student {
    string name;             // letters & spaces only
    string dob;              // digits only, length 6–8
    string enrollDate;       // auto YYYY-MM-DD
    string contact;          // digits only, length 10
    string parentName;       // letters & spaces only
    string parentContact;    // digits only, length 10
    double admissionTotal;
    double admissionBalance;
    double monthlyTuition;
    double tuitionBalance;
};

// Validation helpers

bool isAllLetters(const string &s) {
    if (s.empty()) return false;
    for (char c : s) {
        if (!isalpha(c) && !isspace(c)) return false;
    }

    return true;
}

bool isNDigits(const string &s, int minD, int maxD) {
    if ((int)s.size() < minD || (int)s.size() > maxD) return false;
    for (char c : s) {
        if (!isdigit(c)) return false;
    }
    return true;
}

//  current date in

string today() {
    time_t t = time(nullptr);
    tm *now = localtime(&t);
    stringstream ss;
    ss << (now->tm_year + 1900) << '-'
       << setw(2) << setfill('0') << (now->tm_mon + 1) << '-'
       << setw(2) << setfill('0') << now->tm_mday;
    return ss.str();
}

// File I/O: load & save students.txt

vector<Student> loadStudents(const string &filename = "students.txt") {
    vector<Student> students;
    ifstream in(filename);
    string line;
    while (getline(in, line)) {
        if (line.find('|') == string::npos) continue;
        stringstream ss(line);
        Student s;
        string field;

        getline(ss, s.name, '|');
        getline(ss, s.dob, '|');
        getline(ss, s.enrollDate, '|');
        getline(ss, s.contact, '|');
        getline(ss, s.parentName, '|');
        getline(ss, s.parentContact, '|');
        getline(ss, field, '|'); s.admissionTotal   = stod(field);
        getline(ss, field, '|'); s.admissionBalance = stod(field);
        getline(ss, field, '|'); s.monthlyTuition   = stod(field);
        getline(ss, field);      s.tuitionBalance   = stod(field);

        // trim leading/trailing whitespace:
        auto trim = [&](string &str) {
            size_t a = str.find_first_not_of(" \t\r\n");
            size_t b = str.find_last_not_of(" \t\r\n");
            str = (a == string::npos) ? "" : str.substr(a, b - a + 1);
        };
        trim(s.name);
        trim(s.dob);
        trim(s.enrollDate);
        trim(s.contact);
        trim(s.parentName);
        trim(s.parentContact);

        students.push_back(s);
    }
    return students;
}

void saveStudents(const vector<Student> &students,
                  const string &filename = "students.txt") {
    ofstream out(filename, ios::trunc);
    for (auto &s : students) {
        out << s.name           << " | "
            << s.dob            << " | "
            << s.enrollDate     << " | "
            << s.contact        << " | "
            << s.parentName     << " | "
            << s.parentContact  << " | "
            << s.admissionTotal << " | "
            << s.admissionBalance << " | "
            << s.monthlyTuition << " | "
            << s.tuitionBalance << "\n";
    }
}

// Display all students with dues

void listStudents() {
    auto students = loadStudents();
    if (students.empty()) {
        cout << "No students found.\n\n";
        return;
    }
    cout << left
         << setw(3)  << "#"
         << setw(20) << "Name"
         << setw(12) << "EnrollDate"
         << setw(10) << "AdmDue"
         << setw(10) << "TuitDue"
         << "\n------------------------------------------------\n";
    for (size_t i = 0; i < students.size(); ++i) {
        auto &s = students[i];
        cout << setw(3)   << i + 1
             << setw(20) << s.name
             << setw(12) << s.enrollDate
             << setw(10) << s.admissionBalance
             << setw(10) << s.tuitionBalance
             << "\n";
    }
    cout << "\n";
}

// Add student

void addStudent() {
    Student s;

    cout << "Student full name (letters/spaces only): ";
    getline(cin, s.name);
    if (!isAllLetters(s.name)) {
        cerr << "Error: Name must contain only letters and spaces.\n";
        exit(EXIT_FAILURE);
    }

    cout << "Date of Birth (digits only, length 6–8): ";
    getline(cin, s.dob);
    if (!isNDigits(s.dob, 6, 8)) {
        cerr << "Error: DOB must be 6 to 8 digits.\n";
        exit(EXIT_FAILURE);
    }

    s.enrollDate = today();
    cout << "(Enrollment date: " << s.enrollDate << ")\n";

    cout << "Contact number (exactly 10 digits): ";
    getline(cin, s.contact);
    if (!isNDigits(s.contact, 10, 10)) {
        cerr << "Error: Contact must be exactly 10 digits.\n";
        exit(EXIT_FAILURE);
    }

    cout << "Parent/Guardian name (letters/spaces only): ";
    getline(cin, s.parentName);
    if (!isAllLetters(s.parentName)) {
        cerr << "Error: Parent name must contain only letters and spaces.\n";
        exit(EXIT_FAILURE);
    }

    cout << "Parent/Guardian contact (exactly 10 digits): ";
    getline(cin, s.parentContact);
    if (!isNDigits(s.parentContact, 10, 10)) {
        cerr << "Error: Parent contact must be exactly 10 digits.\n";
        exit(EXIT_FAILURE);
    }

    cout << "Admission fee total: ";
    if (!(cin >> s.admissionTotal)) {
        cerr << "Error: Invalid admission fee.\n";
        exit(EXIT_FAILURE);
    }
    s.admissionBalance = s.admissionTotal;

    cout << "Monthly tuition fee: ";
    if (!(cin >> s.monthlyTuition)) {
        cerr << "Error: Invalid tuition fee.\n";
        exit(EXIT_FAILURE);
    }

    cout << "Initial outstanding months (>=0): ";
    int months;
    if (!(cin >> months) || months < 0) {
        cerr << "Error: Months must be a non-negative integer.\n";
        exit(EXIT_FAILURE);
    }
    s.tuitionBalance = s.monthlyTuition * months;

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    auto students = loadStudents();
    students.push_back(s);
    sort(students.begin(), students.end(),
         [](auto &a, auto &b){ return a.name < b.name; });
    saveStudents(students);

    // Initialize fee log
    ofstream fee("fees_" + s.name + ".txt", ios::app);
    fee << "=== Fee Log for " << s.name << " ===\n"
        << "Date       | Paid   | AdmPaid | TuitPaid | AdmDue | TuitDue\n";
    fee.close();

    cout << "\nStudent added successfully.\n\n";
}

// Record a payment and log with dues

void recordPayment() {
    auto students = loadStudents();
    if (students.empty()) {
        cout << "No students available.\n\n";
        return;
    }
    listStudents();

    cout << "Select student #: ";
    int idx; cin >> idx;
    if (idx < 1 || idx > (int)students.size()) {
        cout << "Invalid selection.\n\n";
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }
    Student &s = students[idx - 1];

    cout << "Payment amount: ";
    double amt;
    cin >> amt;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    double rem = amt, paidA = 0, paidT = 0;
    if (rem > 0 && s.admissionBalance > 0) {
        paidA = min(rem, s.admissionBalance);
        s.admissionBalance -= paidA;
        rem -= paidA;
    }
    if (rem > 0 && s.tuitionBalance > 0) {
        paidT = min(rem, s.tuitionBalance);
        s.tuitionBalance -= paidT;
        rem -= paidT;
    }

    saveStudents(students);

    ofstream fee("fees_" + s.name + ".txt", ios::app);
    fee << setw(10) << today() << " | "
        << setw(6)  << amt       << " | "
        << setw(7)  << paidA     << " | "
        << setw(8)  << paidT     << " | "
        << setw(6)  << s.admissionBalance << " | "
        << setw(6)  << s.tuitionBalance   << "\n";
    if (rem > 0) {
        fee << "Advance credit: " << rem << "\n";
    }
    fee.close();

    cout << "\nPayment recorded.\n\n";
}

// View fee  and  dues

void viewTransactions() {
    auto students = loadStudents();
    if (students.empty()) {
        cout << "No students available.\n\n";
        return;
    }
    listStudents();

    cout << "Select student #: ";
    int idx; cin >> idx;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    if (idx < 1 || idx > (int)students.size()) {
        cout << "Invalid selection.\n\n";
        return;
    }
    Student &s = students[idx - 1];

    ifstream fee("fees_" + s.name + ".txt");
    if (!fee) {
        cout << "No transactions found.\n\n";
        return;
    }
    cout << "\n";
    string line;
    while (getline(fee, line)) {
        cout << line << "\n";
    }
    cout << "\nCurrent Admission Due: " << s.admissionBalance
         << " | Tuition Due: "   << s.tuitionBalance << "\n\n";
}

// Delete multiple  once

void deleteMultipleStudents() {
    auto students = loadStudents();
    if (students.empty()) {
        cout << "No students to delete.\n\n";
        return;
    }
    listStudents();

    cout << "Enter student numbers to delete (space-separated): ";
    string input;
    getline(cin, input);
    stringstream ss(input);
    vector<int> toDelete;
    int x;
    while (ss >> x) {
        if (x >= 1 && x <= (int)students.size()) {
            toDelete.push_back(x);
        }
    }
    if (toDelete.empty()) {
        cout << "No valid selections.\n\n";
        return;
    }

    sort(toDelete.begin(), toDelete.end());
    toDelete.erase(unique(toDelete.begin(), toDelete.end()), toDelete.end());
    reverse(toDelete.begin(), toDelete.end());

    cout << "\nYou will delete:\n";
    for (int i : toDelete) {
        cout << "  " << students[i - 1].name << "\n";
    }
    cout << "Confirm? (y/N): ";
    char c; cin >> c;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    if (c != 'y' && c != 'Y') {
        cout << "Deletion canceled.\n\n";
        return;
    }

    for (int i : toDelete) {
        string fname = "fees_" + students[i - 1].name + ".txt";
        remove(fname.c_str());
        students.erase(students.begin() + (i - 1));
    }
    saveStudents(students);
    cout << "Selected students deleted.\n\n";
}


int main() {
    while (true) {
        cout << "=== School Management CLI ===\n"
             << "1. Add Student\n"
             << "2. List Students\n"
             << "3. Record Fee Payment\n"
             << "4. View Fee Transactions\n"
             << "5. Delete Multiple Students\n"
             << "6. Exit\n"
             << "Choose an option: ";

        int choice;
        cin >> choice;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "\n";

        switch (choice) {
            case 1: addStudent();            break;
            case 2: listStudents();          break;
            case 3: recordPayment();         break;
            case 4: viewTransactions();      break;
            case 5: deleteMultipleStudents();break;
            case 6: cout << "Goodbye!\n";     return 0;
            default:
                cout << "Invalid option.\n\n";
        }
    }
    return 0;
}