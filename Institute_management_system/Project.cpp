#include <iostream>
#include <vector>
#include <string>
#include <iomanip>

using namespace std;

// ─────────────────────────────────────────────
//  DATA STRUCTURES
// ─────────────────────────────────────────────

struct Assignment {
    string subject;
    string title;
    string submittedContent;
    bool submitted;
};

struct Student {
    string id;
    string password;
    string name;
    string branch;
    int semester;
    // Attendance: subject -> {present, total}
    vector<pair<string, pair<int,int>>> attendance; // subject, {present, total}
    // Internal marks: subject -> {mark, max}
    vector<pair<string, pair<int,int>>> internalMarks;
    // Assignments
    vector<Assignment> assignments;
    // Fee
    float totalFee;
    float feePaid;
};

struct Faculty {
    string id;
    string password;
    string name;
    string department;
    vector<string> subjects; // subjects they teach
};

struct ExamSchedule {
    string subject;
    string date;
    string time;
    string venue;
};

// ─────────────────────────────────────────────
//  GLOBAL DATA (in-memory)
// ─────────────────────────────────────────────

vector<Student> students;
vector<Faculty> faculties;
vector<ExamSchedule> examSchedules;

// ─────────────────────────────────────────────
//  UTILITY
// ─────────────────────────────────────────────

void printLine(char c = '-', int n = 50) {
    cout << string(n, c) << endl;
}

void printHeader(const string& title) {
    printLine('=');
    cout << "  " << title << endl;
    printLine('=');
}

Student* findStudent(const string& id) {
    for (auto& s : students)
        if (s.id == id) return &s;
    return nullptr;
}

Faculty* findFaculty(const string& id) {
    for (auto& f : faculties)
        if (f.id == id) return &f;
    return nullptr;
}

// ─────────────────────────────────────────────
//  SEED DATA
// ─────────────────────────────────────────────

void seedData() {
    // Students
    Student s1;
    s1.id = "S001"; s1.password = "pass123";
    s1.name = "Joanne Elizabeth"; s1.branch = "CSE-AI"; s1.semester = 2;
    s1.attendance = {{"Maths", {18, 20}}, {"C++", {15, 20}}, {"Physics", {19, 20}}, {"English", {20, 20}}, {"DSA", {17, 20}}};
    s1.internalMarks = {{"Maths", {42, 50}}, {"C++", {45, 50}}, {"Physics", {38, 50}}, {"English", {47, 50}}, {"DSA", {44, 50}}};
    s1.assignments = {
        {"C++", "OOP Concepts", "", false},
        {"Maths", "Matrix Algebra", "Submitted my solution", true},
        {"DSA", "Linked List Implementation", "", false}
    };
    s1.totalFee = 75000; s1.feePaid = 50000;
    students.push_back(s1);

    Student s2;
    s2.id = "S002"; s2.password = "abc456";
    s2.name = "Nibin Antony"; s2.branch = "CSE-AI"; s2.semester = 2;
    s2.attendance = {{"Maths", {12, 20}}, {"C++", {18, 20}}, {"Physics", {14, 20}}, {"English", {16, 20}}, {"DSA", {20, 20}}};
    s2.internalMarks = {{"Maths", {30, 50}}, {"C++", {48, 50}}, {"Physics", {35, 50}}, {"English", {40, 50}}, {"DSA", {50, 50}}};
    s2.assignments = {
        {"C++", "OOP Concepts", "Done with all questions", true},
        {"Maths", "Matrix Algebra", "", false},
        {"DSA", "Linked List Implementation", "Completed", true}
    };
    s2.totalFee = 75000; s2.feePaid = 75000;
    students.push_back(s2);

    // Faculty
    Faculty f1;
    f1.id = "F001"; f1.password = "faculty123";
    f1.name = "MS. Anjali Murulidharan"; f1.department = "CSE";
    f1.subjects = {"C++", "DSA"};
    faculties.push_back(f1);

    Faculty f2;
    f2.id = "F002"; f2.password = "faculty456";
    f2.name = "Prof. Suresh Pillai"; f2.department = "Science";
    f2.subjects = {"Maths", "Physics"};
    faculties.push_back(f2);

    // Exam Schedule
    examSchedules = {
        {"Maths",   "2026-04-10", "09:00 AM", "Hall A"},
        {"C++",     "2026-04-12", "09:00 AM", "Hall B"},
        {"Physics", "2026-04-14", "02:00 PM", "Hall A"},
        {"English", "2026-04-16", "09:00 AM", "Hall C"},
        {"DSA",     "2026-04-18", "02:00 PM", "Hall B"}
    };
}

// ─────────────────────────────────────────────
//  FEATURE 1: VIEW STUDENT PROFILE
// ─────────────────────────────────────────────

void viewStudentProfile(Student* s) {
    printHeader("STUDENT PROFILE");
    cout << "  Name      : " << s->name << endl;
    cout << "  Student ID: " << s->id << endl;
    cout << "  Branch    : " << s->branch << endl;
    cout << "  Semester  : " << s->semester << endl;
    printLine();
}

// ─────────────────────────────────────────────
//  FEATURE 2: ATTENDANCE
// ─────────────────────────────────────────────

void viewAttendance(Student* s) {
    printHeader("ATTENDANCE");
    cout << left << setw(15) << "Subject"
         << setw(10) << "Present"
         << setw(10) << "Total"
         << setw(10) << "%" << endl;
    printLine();
    for (auto& a : s->attendance) {
        float pct = (a.second.second > 0)
            ? (float)a.second.first / a.second.second * 100 : 0;
        string warn = (pct < 75) ? " !! LOW" : "";
        cout << left << setw(15) << a.first
             << setw(10) << a.second.first
             << setw(10) << a.second.second
             << setw(6)  << fixed << setprecision(1) << pct << "%" << warn << endl;
    }
    printLine();
    cout << "  Note: Minimum 75% attendance required.\n";
}

void markAttendance(Faculty* f) {
    printHeader("MARK ATTENDANCE");
    cout << "Your subjects: ";
    for (auto& sub : f->subjects) cout << sub << "  ";
    cout << endl;
    cout << "Enter subject: ";
    string subject; cin >> subject;

    // Check if subject belongs to faculty
    bool valid = false;
    for (auto& sub : f->subjects) if (sub == subject) { valid = true; break; }
    if (!valid) { cout << "You don't teach this subject!\n"; return; }

    cout << "\nEnter Student ID to mark attendance: ";
    string sid; cin >> sid;
    Student* s = findStudent(sid);
    if (!s) { cout << "Student not found.\n"; return; }

    cout << "Mark as (P)resent or (A)bsent: ";
    char ch; cin >> ch;

    for (auto& a : s->attendance) {
        if (a.first == subject) {
            a.second.second++; // total++
            if (ch == 'P' || ch == 'p') {
                a.second.first++; // present++
                cout << "Marked Present for " << s->name << " in " << subject << ".\n";
            } else {
                cout << "Marked Absent for " << s->name << " in " << subject << ".\n";
            }
            return;
        }
    }
    // Subject not found in student's list — add it
    int present = (ch == 'P' || ch == 'p') ? 1 : 0;
    s->attendance.push_back({subject, {present, 1}});
    cout << "Attendance recorded.\n";
}

// ─────────────────────────────────────────────
//  FEATURE 3: INTERNAL MARKS
// ─────────────────────────────────────────────

void viewInternalMarks(Student* s) {
    printHeader("INTERNAL MARKS");
    cout << left << setw(15) << "Subject"
         << setw(10) << "Marks"
         << setw(10) << "Max"
         << "Grade" << endl;
    printLine();
    for (auto& m : s->internalMarks) {
        float pct = (float)m.second.first / m.second.second * 100;
        string grade = pct >= 90 ? "S" : pct >= 80 ? "A" : pct >= 70 ? "B" : pct >= 60 ? "C" : "F";
        cout << left << setw(15) << m.first
             << setw(10) << m.second.first
             << setw(10) << m.second.second
             << grade << endl;
    }
    printLine();
}

void enterInternalMarks(Faculty* f) {
    printHeader("ENTER INTERNAL MARKS");
    cout << "Your subjects: ";
    for (auto& sub : f->subjects) cout << sub << "  ";
    cout << endl;
    cout << "Enter subject: ";
    string subject; cin >> subject;

    bool valid = false;
    for (auto& sub : f->subjects) if (sub == subject) { valid = true; break; }
    if (!valid) { cout << "You don't teach this subject!\n"; return; }

    cout << "Enter Student ID: ";
    string sid; cin >> sid;
    Student* s = findStudent(sid);
    if (!s) { cout << "Student not found.\n"; return; }

    cout << "Enter marks (out of 50): ";
    int mark; cin >> mark;
    if (mark < 0 || mark > 50) { cout << "Invalid marks.\n"; return; }

    for (auto& m : s->internalMarks) {
        if (m.first == subject) {
            m.second.first = mark;
            cout << "Marks updated for " << s->name << " in " << subject << ".\n";
            return;
        }
    }
    s->internalMarks.push_back({subject, {mark, 50}});
    cout << "Marks entered.\n";
}

// ─────────────────────────────────────────────
//  FEATURE 4: ASSIGNMENTS
// ─────────────────────────────────────────────

void viewAndSubmitAssignments(Student* s) {
    printHeader("ASSIGNMENTS");
    cout << left << setw(5) << "No."
         << setw(12) << "Subject"
         << setw(30) << "Title"
         << "Status" << endl;
    printLine();
    for (int i = 0; i < (int)s->assignments.size(); i++) {
        cout << left << setw(5) << (i+1)
             << setw(12) << s->assignments[i].subject
             << setw(30) << s->assignments[i].title
             << (s->assignments[i].submitted ? "Submitted" : "Pending") << endl;
    }
    printLine();

    cout << "Submit an assignment? (y/n): ";
    char ch; cin >> ch;
    if (ch != 'y' && ch != 'Y') return;

    cout << "Enter assignment number: ";
    int num; cin >> num;
    if (num < 1 || num > (int)s->assignments.size()) { cout << "Invalid.\n"; return; }

    Assignment& asgn = s->assignments[num - 1];
    if (asgn.submitted) { cout << "Already submitted!\n"; return; }

    cin.ignore();
    cout << "Enter your submission text: ";
    getline(cin, asgn.submittedContent);
    asgn.submitted = true;
    cout << "Assignment submitted successfully!\n";
}

// ─────────────────────────────────────────────
//  FEATURE 5: EXAM SCHEDULE
// ─────────────────────────────────────────────

void viewExamSchedule() {
    printHeader("EXAM SCHEDULE");
    cout << left << setw(15) << "Subject"
         << setw(15) << "Date"
         << setw(12) << "Time"
         << "Venue" << endl;
    printLine();
    for (auto& e : examSchedules) {
        cout << left << setw(15) << e.subject
             << setw(15) << e.date
             << setw(12) << e.time
             << e.venue << endl;
    }
    printLine();
}

void addExamSchedule(Faculty* f) {
    printHeader("ADD EXAM SCHEDULE");
    cout << "Enter subject: ";
    string sub; cin >> sub;
    cout << "Enter date (YYYY-MM-DD): ";
    string date; cin >> date;
    cout << "Enter time (e.g. 09:00 AM): ";
    string time; cin.ignore(); getline(cin, time);
    cout << "Enter venue: ";
    string venue; getline(cin, venue);
    examSchedules.push_back({sub, date, time, venue});
    cout << "Exam schedule added!\n";
}

// ─────────────────────────────────────────────
//  FEATURE 6: RESULT VIEW
// ─────────────────────────────────────────────

void viewResult(Student* s) {
    printHeader("RESULT CARD - Semester " + to_string(s->semester));
    cout << "Student: " << s->name << "  |  ID: " << s->id << endl;
    printLine();

    float totalPct = 0;
    int count = 0;
    cout << left << setw(15) << "Subject"
         << setw(10) << "Internal"
         << setw(10) << "Grade"
         << "Status" << endl;
    printLine();
    for (auto& m : s->internalMarks) {
        float pct = (float)m.second.first / m.second.second * 100;
        string grade = pct >= 90 ? "S" : pct >= 80 ? "A" : pct >= 70 ? "B" : pct >= 60 ? "C" : "F";
        string status = (pct >= 40) ? "PASS" : "FAIL";
        cout << left << setw(15) << m.first
             << setw(10) << m.second.first
             << setw(10) << grade
             << status << endl;
        totalPct += pct;
        count++;
    }
    printLine();
    if (count > 0) {
        float avg = totalPct / count;
        string overall = avg >= 90 ? "S" : avg >= 80 ? "A" : avg >= 70 ? "B" : avg >= 60 ? "C" : "F";
        cout << "  Overall CGPA Grade: " << overall
             << "  |  Avg: " << fixed << setprecision(1) << avg << "%" << endl;
    }
    printLine();
}

// ─────────────────────────────────────────────
//  FEATURE 7: FEE STATUS
// ─────────────────────────────────────────────

void viewFeeStatus(Student* s) {
    printHeader("FEE STATUS");
    float pending = s->totalFee - s->feePaid;
    cout << "  Total Fee   : Rs. " << fixed << setprecision(2) << s->totalFee << endl;
    cout << "  Fee Paid    : Rs. " << s->feePaid << endl;
    cout << "  Pending     : Rs. " << pending << endl;
    printLine();
    if (pending <= 0)
        cout << "  Status: FULLY PAID ✓\n";
    else
        cout << "  Status: DUES PENDING\n";
}

// ─────────────────────────────────────────────
//  FEATURE 8: FACULTY PROFILE
// ─────────────────────────────────────────────

void viewFacultyProfile(Faculty* f) {
    printHeader("FACULTY PROFILE");
    cout << "  Name      : " << f->name << endl;
    cout << "  Faculty ID: " << f->id << endl;
    cout << "  Department: " << f->department << endl;
    cout << "  Subjects  : ";
    for (auto& s : f->subjects) cout << s << "  ";
    cout << endl;
    printLine();
}

// ─────────────────────────────────────────────
//  STUDENT PORTAL
// ─────────────────────────────────────────────

void studentPortal() {
    cout << "\nStudent ID: "; string id; cin >> id;
    cout << "Password  : "; string pw; cin >> pw;

    Student* s = findStudent(id);
    if (!s || s->password != pw) {
        cout << "Invalid credentials!\n"; return;
    }

    cout << "\nWelcome, " << s->name << "!\n";
    int choice;
    do {
        printHeader("STUDENT PORTAL");
        cout << "  1. View Profile\n";
        cout << "  2. View Attendance\n";
        cout << "  3. View Internal Marks\n";
        cout << "  4. Assignments\n";
        cout << "  5. Exam Schedule\n";
        cout << "  6. View Result\n";
        cout << "  7. Fee Status\n";
        cout << "  0. Logout\n";
        printLine();
        cout << "Choice: "; cin >> choice;

        switch (choice) {
            case 1: viewStudentProfile(s);         break;
            case 2: viewAttendance(s);             break;
            case 3: viewInternalMarks(s);          break;
            case 4: viewAndSubmitAssignments(s);   break;
            case 5: viewExamSchedule();            break;
            case 6: viewResult(s);                 break;
            case 7: viewFeeStatus(s);              break;
            case 0: cout << "Logged out.\n";       break;
            default: cout << "Invalid choice.\n";  break;
        }
    } while (choice != 0);
}

// ─────────────────────────────────────────────
//  FACULTY PORTAL
// ─────────────────────────────────────────────

void facultyPortal() {
    cout << "\nFaculty ID: "; string id; cin >> id;
    cout << "Password  : "; string pw; cin >> pw;

    Faculty* f = findFaculty(id);
    if (!f || f->password != pw) {
        cout << "Invalid credentials!\n"; return;
    }

    cout << "\nWelcome, " << f->name << "!\n";
    int choice;
    do {
        printHeader("FACULTY PORTAL");
        cout << "  1. View Profile\n";
        cout << "  2. Mark Attendance\n";
        cout << "  3. Enter Internal Marks\n";
        cout << "  4. Add Exam Schedule\n";
        cout << "  5. View Exam Schedule\n";
        cout << "  0. Logout\n";
        printLine();
        cout << "Choice: "; cin >> choice;

        switch (choice) {
            case 1: viewFacultyProfile(f);    break;
            case 2: markAttendance(f);        break;
            case 3: enterInternalMarks(f);    break;
            case 4: addExamSchedule(f);       break;
            case 5: viewExamSchedule();       break;
            case 0: cout << "Logged out.\n";  break;
            default: cout << "Invalid choice.\n"; break;
        }
    } while (choice != 0);
}

// ─────────────────────────────────────────────
//  MAIN
// ─────────────────────────────────────────────

int main() {
    seedData();

    printLine('=', 50);
    cout << "         College ERP System\n";
    cout << "         MITS CSE-AI Department\n";
    printLine('=', 50);

    int choice;
    do {
        cout << "\n  1. Student Login\n";
        cout << "  2. Faculty Login\n";
        cout << "  0. Exit\n";
        printLine();
        cout << "Choice: "; cin >> choice;

        switch (choice) {
            case 1: studentPortal();         break;
            case 2: facultyPortal();         break;
            case 0: cout << "Goodbye!\n";    break;
            default: cout << "Invalid.\n";   break;
        }
    } while (choice != 0);

    return 0;
}