#include <iostream>
#include <fstream>
#include <vector>
#include <iomanip>
#include <sstream>
using namespace std;

#define STUD_FILE "students.txt"
#define USER_FILE "credentials.txt"

struct Student {
    int roll;
    string name;
    float marks;
};

struct User {
    string username;
    string password;
    string role;
};

vector<User> users;
string activeUser, activeRole;

// ---------------- FILE CHECK ----------------
void createFileIfMissing(const string &f) {
    ofstream fout(f, ios::app);
    fout.close();
}

// ---------------- LOAD USERS ----------------
void loadUsers() {
    createFileIfMissing(USER_FILE);
    users.clear();

    ifstream fin(USER_FILE);
    string line;

    while (getline(fin, line)) {
        if (line.empty()) continue;

        stringstream ss(line);
        User u;

        getline(ss, u.username, '|');
        getline(ss, u.password, '|');
        getline(ss, u.role, '|');

        if (!u.username.empty())
            users.push_back(u);
    }
    fin.close();
}

// ---------------- LOGIN ----------------
bool login() {
    string user, pass;

    cout << "\n======== LOGIN ========\n";
    cout << "Username: ";
    cin >> user;
    cout << "Password: ";
    cin >> pass;

    for (auto &u : users) {
        if (u.username == user && u.password == pass) {
            activeUser = u.username;
            activeRole = u.role;
            return true;
        }
    }
    return false;
}

// ---------------- STUDENT FILE OPS ----------------
vector<Student> readStudents() {
    createFileIfMissing(STUD_FILE);
    vector<Student> list;

    ifstream fin(STUD_FILE);
    string line;

    while (getline(fin, line)) {
        if (line.empty()) continue;

        stringstream ss(line);
        Student s;
        string temp;

        getline(ss, temp, '|'); s.roll = stoi(temp);
        getline(ss, s.name, '|');
        getline(ss, temp, '|'); s.marks = stof(temp);

        list.push_back(s);
    }
    return list;
}

void writeStudents(const vector<Student> &list) {
    ofstream fout(STUD_FILE);
    for (auto &s : list) {
        fout << s.roll << "|" << s.name << "|" << s.marks << "\n";
    }
}

// ---------------- OPERATIONS ----------------
void addStudent() {
    auto list = readStudents();
    Student s;

    cout << "Roll No: ";
    cin >> s.roll;
    cin.ignore();

    cout << "Name: ";
    getline(cin, s.name);

    cout << "Marks: ";
    cin >> s.marks;

    list.push_back(s);
    writeStudents(list);

    cout << "Student added.\n";
}

void displayAll() {
    auto list = readStudents();

    cout << "\n" 
         << left << setw(10) << "ROLL"
         << left << setw(25) << "NAME"
         << left << setw(10) << "MARKS" << "\n";

    cout << "----------------------------------------------------\n";

    for (auto &s : list) {
        cout << left << setw(10) << s.roll
             << left << setw(25) << s.name
             << left << setw(10) << s.marks << "\n";
    }
}

void searchStudent() {
    int r;
    cout << "Enter roll: ";
    cin >> r;

    auto list = readStudents();
    for (auto &s : list) {
        if (s.roll == r) {
            cout << "\nFOUND:\n";
            cout << "Roll : " << s.roll << "\n";
            cout << "Name : " << s.name << "\n";
            cout << "Marks: " << s.marks << "\n";
            return;
        }
    }
    cout << "Not found.\n";
}

void updateStudent() {
    int r;
    cout << "Roll to update: ";
    cin >> r;

    auto list = readStudents();
    bool found = false;

    for (auto &s : list) {
        if (s.roll == r) {
            cin.ignore();
            cout << "New name: ";
            getline(cin, s.name);
            cout << "New marks: ";
            cin >> s.marks;
            found = true;
            break;
        }
    }

    writeStudents(list);
    cout << (found ? "Updated.\n" : "Not found.\n");
}

void deleteStudent() {
    int r;
    cout << "Roll to delete: ";
    cin >> r;

    auto list = readStudents();
    vector<Student> newList;
    bool found = false;

    for (auto &s : list) {
        if (s.roll == r) found = true;
        else newList.push_back(s);
    }

    writeStudents(newList);
    cout << (found ? "Deleted.\n" : "Not found.\n");
}

// ---------------- MENUS ----------------
void adminMenu() {
    while (true) {
        cout << "\n--- ADMIN MENU ---\n"
             << "1. Add Student\n"
             << "2. Display Students\n"
             << "3. Search Student\n"
             << "4. Update Student\n"
             << "5. Delete Student\n"
             << "6. Logout\n"
             << "Choice: ";

        int ch; cin >> ch;

        switch (ch) {
            case 1: addStudent(); break;
            case 2: displayAll(); break;
            case 3: searchStudent(); break;
            case 4: updateStudent(); break;
            case 5: deleteStudent(); break;
            case 6: return;
            default: cout << "Invalid.\n";
        }
    }
}

void staffMenu() {
    while (true) {
        cout << "\n--- STAFF MENU ---\n"
             << "1. Display Students\n"
             << "2. Search Student\n"
             << "3. Update Student\n"
             << "4. Logout\n"
             << "Choice: ";

        int ch; cin >> ch;

        switch (ch) {
            case 1: displayAll(); break;
            case 2: searchStudent(); break;
            case 3: updateStudent(); break;
            case 4: return;
            default: cout << "Invalid.\n";
        }
    }
}

void userMenu() {
    while (true) {
        cout << "\n--- USER MENU ---\n"
             << "1. Display Students\n"
             << "2. Search Student\n"
             << "3. Logout\n"
             << "Choice: ";

        int ch; cin >> ch;

        switch (ch) {
            case 1: displayAll(); break;
            case 2: searchStudent(); break;
            case 3: return;
            default: cout << "Invalid.\n";
        }
    }
}

void guestMenu() {
    while (true) {
        cout << "\n--- GUEST MENU ---\n"
             << "1. Display Students\n"
             << "2. Logout\n"
             << "Choice: ";

        int ch; cin >> ch;

        switch (ch) {
            case 1: displayAll(); break;
            case 2: return;
            default: cout << "Invalid.\n";
        }
    }
}

// ---------------- MAIN MENU DISPATCH ----------------
void showMenu() {
    if (activeRole == "ADMIN") adminMenu();
    else if (activeRole == "STAFF") staffMenu();
    else if (activeRole == "USER") userMenu();
    else guestMenu();
}

// ---------------- MAIN ----------------
int main() {
    createFileIfMissing(STUD_FILE);
    loadUsers();

    if (login())
        showMenu();
    else
        cout << "Login Failed!\n";

    return 0;
}
