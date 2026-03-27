#include<iostream>
#include<fstream>
#include<string>
using namespace std;

// ================================================================
// WEEK 1 - OOP: Encapsulation, Abstraction, private/public
// WEEK 2,3 - USER CLASS: Constructors, Destructor, Assignment Op
// Week 1 - Getters/Setters declared here, defined outside class (Week 4)
// ================================================================
class Muser {
private:
    string name, password, role;   // Week 1 - private data (encapsulation)
public:
    Muser() : name(""), password(""), role("") { cout << "Muser default constructor" << endl; }
    Muser(string n, string p, string r) : name(n), password(p), role(r) { cout << "Muser param constructor" << endl; }
    Muser(const Muser& u) { name = u.name; password = u.password; role = u.role; cout << "Muser copy constructor" << endl; }
    ~Muser() { cout << "Muser destructor: " << name << endl; }
    Muser& operator=(const Muser& u) { name = u.name; password = u.password; role = u.role; return *this; }

    // Week 1,4 - Getter/Setter declarations (defined outside class below)
    string getName()  const;   // Week 5 - const member function
    string getRole()  const;   // Week 5 - const member function
    void   setName(string n);
    void   setPassword(string p);

    void signup() {
        ofstream f("users.txt", ios::app);
        cout << "\n--- SIGN UP ---" << endl;
        cout << "Name: "; cin >> name; cout << "Password: "; cin >> password;
        cout << "Role (admin/teacher/student): "; cin >> role;
        f << name << " " << password << " " << role << endl; f.close();
        cout << "Account created! Please Sign In." << endl;
    }
    bool signin() {
        ifstream f("users.txt"); string n, p;
        cout << "\n--- SIGN IN ---" << endl;
        cout << "Name: "; cin >> n; cout << "Password: "; cin >> p;
        while (f >> name >> password >> role)
            if (name == n && password == p) { cout << "Login Successful! Welcome " << name << " (" << role << ")" << endl; f.close(); return true; }
        f.close(); cout << "Login Failed! Wrong username or password." << endl; return false;
    }
    bool operator==(const Muser& u) const { return (name == u.name && role == u.role); }  // Week 5,7
    friend ostream& operator<<(ostream& out, const Muser& u) { out << "User: " << u.name << " | Role: " << u.role; return out; }
};
// Week 4 - Separate definition of member functions outside class
string Muser::getName()       const { return name; }
string Muser::getRole()       const { return role; }
void   Muser::setName(string n) { name = n; }
void   Muser::setPassword(string p) { password = p; }

// ================================================================
// WEEK 2,3,4,5 - STUDENT CLASS
// Week 3 - DEEP COPY via pointer member
// Week 4 - Getters/Setters declared, defined outside
// Week 5 - const member functions
// ================================================================
struct SRecord { int roll; string name, subject, grade; float marks; };

class Student {
private:
    SRecord rec[100];
    int     total;
    float* topMarks;            // Week 3 - pointer for deep copy
    static int count;            // Week 5 - static member
public:
    Student() : total(0) { count++; topMarks = new float(0.0); cout << "Student constructor" << endl; loadData(); }
    Student(const Student& s) {  // Week 3 - DEEP copy constructor
        total = s.total;
        for (int i = 0;i < total;i++) rec[i] = s.rec[i];
        topMarks = new float(*s.topMarks);   // new memory = deep copy
        count++; cout << "Student deep copy constructor" << endl;
    }
    ~Student() { delete topMarks; count--; cout << "Student destructor" << endl; }
    Student& operator=(const Student& s) {
        if (this != &s) { total = s.total; for (int i = 0;i < total;i++) rec[i] = s.rec[i]; delete topMarks; topMarks = new float(*s.topMarks); }
        return *this;
    }

    // Week 1,4 - Getter/Setter declarations (defined outside class)
    int    getTotal() const;          // Week 5 - const member function
    float  getTopMarks() const;       // Week 5 - const member function
    void   setTotal(int t);
    static int getCount();            // Week 5 - static function

    // Week 4 - cascaded call using this pointer
    Student& setTotalChain(int t) { total = t; return *this; }

    string calcGrade(float m) { if (m >= 90) return "A+"; else if (m >= 80) return "A"; else if (m >= 70) return "B"; else if (m >= 60) return "C"; else return "F"; }

    void addStudent() {
        cout << "Roll: ";cin >> rec[total].roll; cout << "Name: ";cin >> rec[total].name;
        cout << "Subject: ";cin >> rec[total].subject; cout << "Marks: ";cin >> rec[total].marks;
        rec[total].grade = calcGrade(rec[total].marks);
        if (rec[total].marks > *topMarks) *topMarks = rec[total].marks;
        total++; saveData(); cout << "Student marks added!" << endl;
    }
    void viewAll() {
        loadData(); if (total == 0) { cout << "No records." << endl;return; }
        cout << "\nRoll  Name        Subject    Marks  Grade" << endl << "------------------------------------------" << endl;
        for (int i = 0;i < total;i++) cout << rec[i].roll << "  " << rec[i].name << "  " << rec[i].subject << "  " << rec[i].marks << "  " << rec[i].grade << endl;
    }
    void searchByRoll() {
        int r; cout << "Roll No: ";cin >> r; loadData();
        for (int i = 0;i < total;i++) if (rec[i].roll == r) { cout << "Name: " << rec[i].name << " | Subject: " << rec[i].subject << " | Marks: " << rec[i].marks << " | Grade: " << rec[i].grade << endl; return; }
        cout << "Not found!" << endl;
    }
    void viewMyRecord(string sName) {
        loadData(); bool found = false;
        for (int i = 0;i < total;i++) if (rec[i].name == sName) { cout << "Marks: " << rec[i].marks << " | Grade: " << rec[i].grade << endl; found = true; }
        if (!found) cout << "No record found for: " << sName << endl;
    }
    void deleteStudent() {
        int r; cout << "Roll No to delete: ";cin >> r; loadData();
        for (int i = 0;i < total;i++) if (rec[i].roll == r) { for (int j = i;j < total - 1;j++) rec[j] = rec[j + 1]; total--; saveData(); cout << "Deleted!" << endl; return; }
        cout << "Not found!" << endl;
    }
    void report() {
        loadData(); int p = 0; float t = 0;
        for (int i = 0;i < total;i++) { t += rec[i].marks;if (rec[i].marks >= 60)p++; }
        cout << "Total: " << total << " | Passed: " << p << " | Avg: " << (total ? t / total : 0) << " | Top: " << *topMarks << " | Count: " << getCount() << endl;
    }
    void compare(Student s) { if (total > 0 && s.total > 0) cout << (rec[0].marks > s.rec[0].marks ? rec[0].name : s.rec[0].name) << " has higher marks!" << endl; }  // Week 4 - obj as arg
    Student getTop(Student s) { return (total > 0 && s.total > 0 && rec[0].marks >= s.rec[0].marks) ? *this : s; }  // Week 4 - obj as return
    bool operator>(const Student& s)  const { return total > s.total; }   // Week 5,7
    bool operator==(const Student& s) const { return total == s.total; }  // Week 5,7
    friend ostream& operator<<(ostream& out, const Student& s) { out << "Student Records: " << s.total << " | Top: " << *s.topMarks; return out; }
    void saveData() { ofstream f("students.txt"); f << total << endl; for (int i = 0;i < total;i++) f << rec[i].roll << " " << rec[i].name << " " << rec[i].subject << " " << rec[i].marks << " " << rec[i].grade << endl; f.close(); }
    void loadData() { ifstream f("students.txt"); if (!f)return; f >> total; for (int i = 0;i < total;i++) f >> rec[i].roll >> rec[i].name >> rec[i].subject >> rec[i].marks >> rec[i].grade; f.close(); }
};
int Student::count = 0;
// Week 4 - Separate definition of member functions outside class
int   Student::getTotal()    const { return total; }
float Student::getTopMarks() const { return *topMarks; }
void  Student::setTotal(int t) { total = t; }
int   Student::getCount() { return count; }

// ================================================================
// WEEK 2,3,4,5 - TEACHER CLASS
// Week 4 - Getter/Setter declared, defined outside
// Week 5 - const member functions
// ================================================================
struct TRecord { int id; string name, subject, classA; };

class Teacher {
private:
    TRecord rec[100]; int total;
    static int count;            // Week 5 - static member
public:
    Teacher() : total(0) { count++; cout << "Teacher constructor" << endl; loadData(); }
    Teacher(const Teacher& t) { total = t.total; for (int i = 0;i < total;i++) rec[i] = t.rec[i]; count++; cout << "Teacher copy constructor" << endl; }
    ~Teacher() { count--; cout << "Teacher destructor" << endl; }
    Teacher& operator=(const Teacher& t) { total = t.total; for (int i = 0;i < total;i++) rec[i] = t.rec[i]; return *this; }

    // Week 1,4 - Getter/Setter declarations (defined outside class)
    int  getTotal() const;       // Week 5 - const member function
    void setTotal(int t);
    static int getCount();       // Week 5 - static function

    // Week 4 - cascaded call
    Teacher& setTotalChain(int t) { total = t; return *this; }

    void addTeacher() { cout << "ID: ";cin >> rec[total].id; cout << "Name: ";cin >> rec[total].name; cout << "Subject: ";cin >> rec[total].subject; cout << "Class: ";cin >> rec[total].classA; total++; saveData(); cout << "Teacher added!" << endl; }
    void viewAll() { loadData(); if (total == 0) { cout << "No records." << endl;return; } cout << "\nID   Name        Subject    Class" << endl << "----------------------------------" << endl; for (int i = 0;i < total;i++) cout << rec[i].id << "  " << rec[i].name << "  " << rec[i].subject << "  " << rec[i].classA << endl; }
    void searchByID() { int id; cout << "Teacher ID: ";cin >> id; loadData(); for (int i = 0;i < total;i++) if (rec[i].id == id) { cout << "Name: " << rec[i].name << " | Subject: " << rec[i].subject << " | Class: " << rec[i].classA << endl; return; } cout << "Not found!" << endl; }
    void deleteTeacher() { int id; cout << "ID to delete: ";cin >> id; loadData(); for (int i = 0;i < total;i++) if (rec[i].id == id) { for (int j = i;j < total - 1;j++) rec[j] = rec[j + 1]; total--; saveData(); cout << "Deleted!" << endl; return; } cout << "Not found!" << endl; }
    void report() { loadData(); cout << "Total Teachers: " << total << " | Count: " << getCount() << endl; }
    bool operator==(const Teacher& t) const { return total == t.total; }  // Week 5,7
    friend ostream& operator<<(ostream& out, const Teacher& t) { out << "Teacher Records: " << t.total; return out; }
    void saveData() { ofstream f("teachers.txt"); f << total << endl; for (int i = 0;i < total;i++) f << rec[i].id << " " << rec[i].name << " " << rec[i].subject << " " << rec[i].classA << endl; f.close(); }
    void loadData() { ifstream f("teachers.txt"); if (!f)return; f >> total; for (int i = 0;i < total;i++) f >> rec[i].id >> rec[i].name >> rec[i].subject >> rec[i].classA; f.close(); }
};
int Teacher::count = 0;
// Week 4 - Separate definition outside class
int  Teacher::getTotal() const { return total; }
void Teacher::setTotal(int t) { total = t; }
int  Teacher::getCount() { return count; }

// ================================================================
// WEEK 5,6 - ADMIN CLASS
// ================================================================
class Admin {
private:
    static int count;
public:
    Admin() { count++; cout << "Admin constructor" << endl; }
    Admin(const Admin&) { count++; cout << "Admin copy constructor" << endl; }
    ~Admin() { count--; cout << "Admin destructor" << endl; }
    Admin& operator=(const Admin&) { return *this; }
    static int getCount() { return count; }   // Week 5 - static function
    void panel() {
        Student* s = new Student(); Teacher* t = new Teacher(); int ch;  // Week 6 - new
        do {
            cout << "\n=== ADMIN PANEL ===" << endl;
            cout << "1.View Students   2.Search Student  3.Delete Student" << endl;
            cout << "4.Add Teacher     5.View Teachers   6.Search Teacher  7.Delete Teacher" << endl;
            cout << "8.Student Report  9.Teacher Report  10.Back" << endl << "Choice: "; cin >> ch;
            if (ch == 1) s->viewAll();        // Week 6 - arrow ->
            else if (ch == 2) s->searchByRoll();
            else if (ch == 3) s->deleteStudent();
            else if (ch == 4) t->addTeacher();
            else if (ch == 5) t->viewAll();
            else if (ch == 6) t->searchByID();
            else if (ch == 7) t->deleteTeacher();
            else if (ch == 8) s->report();
            else if (ch == 9) t->report();
        } while (ch != 10);
        cout << *s << endl; cout << *t << endl;  // Week 7 - <<
        delete s; delete t;              // Week 6 - delete
    }
    bool operator==(const Admin&) const { return true; }  // Week 5,7
    friend ostream& operator<<(ostream& out, const Admin& a) { out << "Admin | Count: " << a.count; return out; }
};
int Admin::count = 0;

void teacherPanel() {
    Student* s = new Student(); Teacher* t = new Teacher(); int ch;  // Week 6 - new
    do {
        cout << "\n=== TEACHER PANEL ===" << endl;
        cout << "1.Add Student Marks  2.View Students  3.Search Student  4.Student Report" << endl;
        cout << "5.View Teachers      6.Search Teacher 7.Back" << endl << "Choice: "; cin >> ch;
        if (ch == 1) s->addStudent();
        else if (ch == 2) s->viewAll();
        else if (ch == 3) s->searchByRoll();
        else if (ch == 4) s->report();
        else if (ch == 5) t->viewAll();
        else if (ch == 6) t->searchByID();
    } while (ch != 7);
    delete s; delete t;  // Week 6 - delete
}

void studentPanel(string sName) {
    Student* s = new Student(); int ch;  // Week 6 - new
    do {
        cout << "\n=== STUDENT PANEL ===" << endl << "1.View My Marks & Grade  2.Back" << endl << "Choice: "; cin >> ch;
        if (ch == 1) s->viewMyRecord(sName);
    } while (ch != 2);
    delete s;  // Week 6 - delete
}

int main() {
    cout << "========================================" << endl;
    cout << "   SCHOOL MANAGEMENT SYSTEM" << endl;
    cout << "========================================" << endl;
    Muser user; int ch;
    do {
        cout << "\n1.Sign Up  2.Sign In  3.Exit" << endl << "Choice: "; cin >> ch;
        if (ch == 1) user.signup();
        else if (ch == 2 && user.signin()) {
            Muser copy = user;           // Week 3 - copy constructor
            Muser assign; assign = user; // Week 2 - assignment operator
            if (user == copy) cout << "Session verified!" << endl;  // Week 7
            cout << user << endl;          // Week 7 - <<

            // Week 5 - const object: can only call const functions
            const Muser& cUser = user;
            cout << "Logged in as: " << cUser.getName() << " | Role: " << cUser.getRole() << endl;  // Week 1,4,5

            // Week 1,4 - setters demo
            user.setName(user.getName());
            user.setPassword(user.getName());  // resets to same, just demos setter

            if (user.getRole() == "admin") { Admin* a = new Admin(); a->panel(); cout << *a << endl; delete a; }  // Week 6
            else if (user.getRole() == "teacher") teacherPanel();
            else if (user.getRole() == "student") studentPanel(user.getName());
            else cout << "Unknown role!" << endl;
        }
    } while (ch != 3);
    cout << "Thank you!" << endl;
    return 0;
}
