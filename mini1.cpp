// ============================================================================
//  COLLEGE ADMISSION AND ENROLLMENT MANAGEMENT SYSTEM
//  Concepts used: Classes & Objects, Constructors, Inheritance,
//                 Function Overloading, File Handling
//  Works on: Visual Studio (C++14 or later), also g++/clang++
// ============================================================================
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <algorithm>
#include <iomanip>
#include <limits>
using namespace std;

// ----------------------------------------------------------------------------
// Helper: split a line such as "1001|Aarav|19" into pieces using '|'
// ----------------------------------------------------------------------------
vector<string> splitLine(const string& line, char delim = '|') {
    vector<string> parts;
    string item;
    stringstream ss(line);
    while (getline(ss, item, delim)) parts.push_back(item);
    return parts;
}

// ----------------------------------------------------------------------------
// CLASS 1: Course  (a simple class with constructors)
// ----------------------------------------------------------------------------
class Course {
public:
    string code, name;
    int totalSeats, filledSeats;
    double cutoff;      // minimum percentage required
    double fee;         // yearly fee

    Course() : code(""), name(""), totalSeats(0), filledSeats(0), cutoff(0), fee(0) {}   // default constructor

    Course(string c, string n, int seats, double cut, double f)                        // parameterized constructor
        : code(c), name(n), totalSeats(seats), filledSeats(0), cutoff(cut), fee(f) {}

    int seatsLeft() const { return totalSeats - filledSeats; }
};

// ----------------------------------------------------------------------------
// CLASS 2: Person  (BASE CLASS)
// ----------------------------------------------------------------------------
class Person {
protected:
    string name;
    int age;
    string phone;
public:
    Person() : name("Unknown"), age(0), phone("N/A") {}                                 // default constructor
    Person(string n, int a, string p) : name(n), age(a), phone(p) {}                    // parameterized constructor
    virtual ~Person() {}

    string getName() const { return name; }

    virtual void display() const {
        cout << "  Name   : " << name << "\n"
             << "  Age    : " << age << "\n"
             << "  Phone  : " << phone << "\n";
    }
};

// ----------------------------------------------------------------------------
// CLASS 3: Applicant  (DERIVED from Person - single inheritance)
// ----------------------------------------------------------------------------
class Applicant : public Person {
protected:
    int applicationId;
    double percentage;
    string courseCode;
    string status;                 // Applied / Admitted / Waitlisted / Rejected / Enrolled
    static int nextId;             // shared counter to auto-generate IDs
public:
    // Constructor overloading: three ways of creating an Applicant
    Applicant() : Person(), applicationId(0), percentage(0), courseCode(""), status("Applied") {}

    Applicant(string n, int a, string p, double pct, string course)                     // new application (auto ID)
        : Person(n, a, p), applicationId(nextId++), percentage(pct),
          courseCode(course), status("Applied") {}

    Applicant(int id, string n, int a, string p, double pct, string course, string st)  // used when loading from file
        : Person(n, a, p), applicationId(id), percentage(pct), courseCode(course), status(st) {
        if (id >= nextId) nextId = id + 1;
    }

    int getId() const { return applicationId; }
    double getPercentage() const { return percentage; }
    string getCourse() const { return courseCode; }
    string getStatus() const { return status; }
    void setStatus(const string& s) { status = s; }

    // Function overriding (runtime polymorphism)
    void display() const override {
        cout << "  Application ID : " << applicationId << "\n";
        Person::display();                                      // reuse base-class display
        cout << "  Percentage     : " << fixed << setprecision(2) << percentage << "%\n"
             << "  Course Applied : " << courseCode << "\n"
             << "  Status         : " << status << "\n";
    }

    // Convert object to one line of text for file storage
    string toFileString() const {
        stringstream ss;
        ss << applicationId << '|' << name << '|' << age << '|' << phone << '|'
           << percentage << '|' << courseCode << '|' << status;
        return ss.str();
    }
};
int Applicant::nextId = 1001;      // static member definition

// ----------------------------------------------------------------------------
// CLASS 4: Student  (DERIVED from Applicant - multilevel inheritance)
//          Person -> Applicant -> Student
// ----------------------------------------------------------------------------
class Student : public Applicant {
    string rollNo;
    double totalFee, feePaid;
public:
    Student() : Applicant(), rollNo(""), totalFee(0), feePaid(0) {}

    // Create a Student from an admitted Applicant
    Student(const Applicant& a, string roll, double total, double paid)
        : Applicant(a), rollNo(roll), totalFee(total), feePaid(paid) {
        status = "Enrolled";
    }

    // Used when loading from file
    Student(int id, string n, int a, string p, double pct, string course,
            string roll, double total, double paid)
        : Applicant(id, n, a, p, pct, course, "Enrolled"),
          rollNo(roll), totalFee(total), feePaid(paid) {}

    string getRoll() const { return rollNo; }

    void display() const override {
        cout << "  Roll No        : " << rollNo << "\n";
        Applicant::display();
        cout << "  Net Fee        : Rs." << fixed << setprecision(2) << totalFee << "\n"
             << "  Fee Paid       : Rs." << feePaid << "\n";
    }

    string toFileString() const {
        stringstream ss;
        ss << applicationId << '|' << name << '|' << age << '|' << phone << '|'
           << percentage << '|' << courseCode << '|' << rollNo << '|' << totalFee << '|' << feePaid;
        return ss.str();
    }
};

// ----------------------------------------------------------------------------
// CLASS 5: AdmissionSystem  (manages everything, owns the file handling)
// ----------------------------------------------------------------------------
class AdmissionSystem {
    vector<Course> courses;
    vector<Applicant> applicants;
    vector<Student> students;
    const string applicantFile = "applicants.txt";
    const string studentFile   = "students.txt";

public:
    AdmissionSystem() {
        // Constructor: set up courses and load saved data from files
        courses.push_back(Course("CSE",  "Computer Science", 3, 85.0, 120000));
        courses.push_back(Course("ECE",  "Electronics",      3, 75.0, 100000));
        courses.push_back(Course("MECH", "Mechanical",       2, 60.0,  90000));
        loadFromFiles();
    }

    // ===================== FILE HANDLING =====================
    void saveToFiles() const {
        ofstream af(applicantFile);                 // opens (and overwrites) the file
        for (const auto& a : applicants) af << a.toFileString() << "\n";
        af.close();

        ofstream sf(studentFile);
        for (const auto& s : students) sf << s.toFileString() << "\n";
        sf.close();
    }

    void loadFromFiles() {
        string line;
        ifstream af(applicantFile);                 // opens file for reading
        if (af.is_open()) {
            while (getline(af, line)) {
                vector<string> p = splitLine(line);
                if (p.size() == 7)
                    applicants.push_back(Applicant(stoi(p[0]), p[1], stoi(p[2]), p[3],
                                                   stod(p[4]), p[5], p[6]));
            }
            af.close();
        }
        ifstream sf(studentFile);
        if (sf.is_open()) {
            while (getline(sf, line)) {
                vector<string> p = splitLine(line);
                if (p.size() == 9)
                    students.push_back(Student(stoi(p[0]), p[1], stoi(p[2]), p[3], stod(p[4]),
                                               p[5], p[6], stod(p[7]), stod(p[8])));
            }
            sf.close();
        }
        // Recount filled seats from saved data
        for (const auto& a : applicants)
            if (a.getStatus() == "Admitted" || a.getStatus() == "Enrolled")
                if (Course* c = findCourse(a.getCourse())) c->filledSeats++;
    }

    // ===================== CORE FEATURES =====================
    Course* findCourse(const string& code) {
        for (auto& c : courses) if (c.code == code) return &c;
        return nullptr;
    }

    void addApplicant(const Applicant& a) {
        applicants.push_back(a);
        saveToFiles();
    }

    // ---------- FUNCTION OVERLOADING #1: search ----------
    const Applicant* search(int id) const {                        // search by ID
        for (const auto& a : applicants) if (a.getId() == id) return &a;
        return nullptr;
    }
    const Applicant* search(const string& name) const {            // search by name
        for (const auto& a : applicants) if (a.getName() == name) return &a;
        return nullptr;
    }

    // ---------- FUNCTION OVERLOADING #2: calculateFee ----------
    double calculateFee(const Course& c) const { return c.fee; }                       // full fee
    double calculateFee(const Course& c, double scholarshipPct) const {                // fee after scholarship
        return c.fee - (c.fee * scholarshipPct / 100.0);
    }

    // ---------- FUNCTION OVERLOADING #3: showRecords ----------
    void showRecords() const {                                      // all applicants
        if (applicants.empty()) { cout << "  No applicants yet.\n"; return; }
        for (const auto& a : applicants) { a.display(); cout << "  ---------------------------\n"; }
    }
    void showRecords(const string& status) const {                  // filtered by status
        bool found = false;
        for (const auto& a : applicants)
            if (a.getStatus() == status) { a.display(); cout << "  ---------------------------\n"; found = true; }
        if (!found) cout << "  No applicants with status: " << status << "\n";
    }

    // Merit-based admission: highest percentage gets seats first
    void processAdmissions() {
        vector<Applicant*> pending;
        for (auto& a : applicants) if (a.getStatus() == "Applied") pending.push_back(&a);

        sort(pending.begin(), pending.end(),
             [](Applicant* x, Applicant* y) { return x->getPercentage() > y->getPercentage(); });

        for (Applicant* a : pending) {
            Course* c = findCourse(a->getCourse());
            if (!c || a->getPercentage() < c->cutoff) a->setStatus("Rejected");
            else if (c->seatsLeft() > 0) { a->setStatus("Admitted"); c->filledSeats++; }
            else a->setStatus("Waitlisted");
            cout << "  " << left << setw(10) << a->getName() << " (" << fixed << setprecision(1)
                 << setw(5) << a->getPercentage() << "%) " << setw(5) << a->getCourse()
                 << " -> " << a->getStatus() << "\n";
        }
        if (pending.empty()) cout << "  No pending applications.\n";
        saveToFiles();
    }

    // Enroll an admitted applicant (creates a Student object)
    void enroll(int id) {
        for (auto& a : applicants) {
            if (a.getId() != id) continue;
            if (a.getStatus() != "Admitted") {
                cout << "  Cannot enroll. Current status: " << a.getStatus() << "\n"; return;
            }
            Course* c = findCourse(a.getCourse());
            double fee = (a.getPercentage() >= 90.0) ? calculateFee(*c, 25.0)   // overloaded call with scholarship
                                                     : calculateFee(*c);        // overloaded call without
            string roll = "ENR26" + to_string(a.getId());
            students.push_back(Student(a, roll, fee, fee));
            a.setStatus("Enrolled");
            saveToFiles();
            cout << "  Enrolled successfully! Roll No: " << roll << "\n"
                 << "  Fee payable: Rs." << fixed << setprecision(2) << fee
                 << (a.getPercentage() >= 90.0 ? "  (25% merit scholarship applied)" : "") << "\n";
            return;
        }
        cout << "  Application ID not found.\n";
    }

    void showStudents() const {
        if (students.empty()) { cout << "  No students enrolled yet.\n"; return; }
        for (const auto& s : students) { s.display(); cout << "  ---------------------------\n"; }
    }

    // Promote waitlisted applicants into free seats (highest percentage first, per course)
    void promoteWaitlist() {
        bool any = false;
        for (auto& c : courses) {
            while (c.seatsLeft() > 0) {
                Applicant* best = nullptr;
                for (auto& a : applicants)
                    if (a.getStatus() == "Waitlisted" && a.getCourse() == c.code &&
                        (!best || a.getPercentage() > best->getPercentage()))
                        best = &a;
                if (!best) break;                       // nobody left on this waitlist
                best->setStatus("Admitted");
                c.filledSeats++;
                cout << "  " << best->getName() << " (ID " << best->getId() << ") moved from Waitlisted to Admitted in "
                     << c.code << ". Use option 7 to enroll.\n";
                any = true;
            }
        }
        if (!any) cout << "  No waitlisted applicants could be promoted (no free seats or empty waitlist).\n";
        saveToFiles();
    }

    // Delete any applicant (any status) by application ID
    void deleteApplicant(int id) {
        auto it = find_if(applicants.begin(), applicants.end(),
                          [id](const Applicant& a) { return a.getId() == id; });
        if (it == applicants.end()) { cout << "  Application ID not found.\n"; return; }

        if (it->getStatus() == "Enrolled") { deleteStudent(id); return; }   // also removes student record

        bool heldSeat = (it->getStatus() == "Admitted");
        string course = it->getCourse();
        applicants.erase(it);
        if (heldSeat)
            if (Course* c = findCourse(course)) c->filledSeats--;
        saveToFiles();
        cout << "  Applicant " << id << " deleted.\n";
        if (heldSeat) promoteWaitlist();                // freed seat goes to the waitlist
    }

    // Delete several applicants/students at once (IDs separated by spaces), promote waitlist once at the end
    void deleteMultiple(const vector<int>& ids) {
        int deleted = 0;
        for (int id : ids) {
            auto it = find_if(applicants.begin(), applicants.end(),
                              [id](const Applicant& a) { return a.getId() == id; });
            if (it == applicants.end()) { cout << "  ID " << id << " not found, skipped.\n"; continue; }

            string status = it->getStatus(), course = it->getCourse();
            if (status == "Enrolled")                    // also remove the student record
                students.erase(remove_if(students.begin(), students.end(),
                                         [id](const Student& st) { return st.getId() == id; }),
                               students.end());
            applicants.erase(it);
            if (status == "Admitted" || status == "Enrolled")      // these hold a seat
                if (Course* c = findCourse(course)) c->filledSeats--;
            cout << "  Deleted ID " << id << " (" << status << ")\n";
            deleted++;
        }
        saveToFiles();
        cout << "  " << deleted << " record(s) deleted.\n";
        if (deleted > 0) promoteWaitlist();              // fill freed seats from the waitlist
    }

    // Delete EVERYTHING (all applicants and students)
    void deleteAll() {
        applicants.clear();
        students.clear();
        for (auto& c : courses) c.filledSeats = 0;
        saveToFiles();
        cout << "  All applicants and students deleted.\n";
    }

    // Delete an enrolled student by application ID
    void deleteStudent(int id) {
        // 1. find and remove from students vector
        auto sIt = find_if(students.begin(), students.end(),
                           [id](const Student& s) { return s.getId() == id; });
        if (sIt == students.end()) {
            cout << "  No enrolled student with ID " << id << ".\n";
            return;
        }
        string course = sIt->getCourse();
        students.erase(sIt);

        // 2. remove the matching applicant record too
        applicants.erase(remove_if(applicants.begin(), applicants.end(),
                                   [id](const Applicant& a) { return a.getId() == id; }),
                         applicants.end());

        // 3. give the seat back to the course
        if (Course* c = findCourse(course)) c->filledSeats--;

        saveToFiles();   // rewrites applicants.txt and students.txt
        cout << "  Student " << id << " deleted.\n";
        promoteWaitlist();                              // freed seat goes to the waitlist
    }

    void showCourses() const {
        cout << "  " << left << setw(6) << "Code" << setw(20) << "Course" << setw(8) << "Seats"
             << setw(8) << "Filled" << setw(8) << "Left" << setw(9) << "Cutoff" << "Fee\n";
        for (const auto& c : courses)
            cout << "  " << left << setw(6) << c.code << setw(20) << c.name << setw(8) << c.totalSeats
                 << setw(8) << c.filledSeats << setw(8) << c.seatsLeft()
                 << setw(9) << c.cutoff << (long long)c.fee << "\n";
    }

    void loadDemoData() {
        addApplicant(Applicant("Aarav",   19, "9876500001", 96.5, "CSE"));
        addApplicant(Applicant("Diya",    18, "9876500002", 91.0, "CSE"));
        addApplicant(Applicant("Rohan",   19, "9876500003", 88.0, "CSE"));
        addApplicant(Applicant("Sneha",   18, "9876500004", 86.0, "CSE"));
        addApplicant(Applicant("Karthik", 19, "9876500005", 78.0, "ECE"));
        addApplicant(Applicant("Meera",   18, "9876500006", 55.0, "MECH"));
        cout << "  6 demo applicants added.\n";
    }
};

// ----------------------------------------------------------------------------
// Input helpers
// ----------------------------------------------------------------------------
int readInt(const string& prompt) {
    int x;
    cout << prompt;
    while (!(cin >> x)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "  Invalid number, try again: ";
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return x;
}
double readDouble(const string& prompt) {
    double x;
    cout << prompt;
    while (!(cin >> x)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "  Invalid number, try again: ";
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return x;
}
string readLine(const string& prompt) {
    string s;
    cout << prompt;
    getline(cin, s);
    return s;
}

// ----------------------------------------------------------------------------
// MAIN: menu-driven program
// ----------------------------------------------------------------------------
int main() {
    AdmissionSystem system;      // object creation -> constructor loads files
    int choice;

    do {
        cout << "\n=========================================\n"
             << "  COLLEGE ADMISSION & ENROLLMENT SYSTEM\n"
             << "=========================================\n"
             << "  1. Submit new application\n"
             << "  2. View all applicants\n"
             << "  3. View applicants by status\n"
             << "  4. Search applicant by ID\n"
             << "  5. Search applicant by name\n"
             << "  6. Run merit-based admissions\n"
             << "  7. Enroll admitted applicant\n"
             << "  8. View enrolled students\n"
             << "  9. View course seat status\n"
             << "  10. Load demo data\n"
             << "  11. Delete enrolled student\n"
             << "  12. Promote waitlisted applicants\n"
             << "  13. Delete applicant (any status)\n"
             << "  14. Delete multiple entries (enter several IDs)\n"
             << "  15. Delete ALL entries\n"
             << "  0. Exit\n";
        choice = readInt("  Enter choice: ");
        cout << "\n";

        switch (choice) {
        case 1: {
            string name  = readLine("  Name: ");
            int age      = readInt("  Age: ");
            string phone = readLine("  Phone: ");
            double pct   = readDouble("  Percentage: ");
            string code  = readLine("  Course code (CSE/ECE/MECH): ");
            Applicant a(name, age, phone, pct, code);
            system.addApplicant(a);
            cout << "  Application submitted. Your ID is " << a.getId() << "\n";
            break;
        }
        case 2: system.showRecords(); break;
        case 3: system.showRecords(readLine("  Status (Applied/Admitted/Waitlisted/Rejected/Enrolled): ")); break;
        case 4: {
            const Applicant* a = system.search(readInt("  Enter ID: "));
            if (a) a->display(); else cout << "  Not found.\n";
            break;
        }
        case 5: {
            const Applicant* a = system.search(readLine("  Enter name: "));
            if (a) a->display(); else cout << "  Not found.\n";
            break;
        }
        case 6: system.processAdmissions(); break;
        case 7: system.enroll(readInt("  Enter Application ID to enroll: ")); break;
        case 8: system.showStudents(); break;
        case 9: system.showCourses(); break;
        case 10: system.loadDemoData(); break;
        case 11: system.deleteStudent(readInt("  Enter Application ID to delete: ")); break;
        case 12: system.promoteWaitlist(); break;
        case 13: system.deleteApplicant(readInt("  Enter Application ID to delete: ")); break;
        case 14: {
            stringstream ss(readLine("  Enter IDs to delete, separated by spaces (e.g. 1001 1003 1005): "));
            vector<int> ids; int id;
            while (ss >> id) ids.push_back(id);
            if (ids.empty()) cout << "  No valid IDs entered.\n";
            else system.deleteMultiple(ids);
            break;
        }
        case 15:
            if (readLine("  This deletes ALL records. Type YES to confirm: ") == "YES") system.deleteAll();
            else cout << "  Cancelled.\n";
            break;
        case 0: cout << "  Data saved to applicants.txt and students.txt. Goodbye!\n"; break;
        default: cout << "  Invalid choice.\n";
        }
    } while (choice != 0);

    return 0;
}
