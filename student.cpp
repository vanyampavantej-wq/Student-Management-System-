#include <iostream>
#include <fstream>
#include <vector>
using namespace std;

class Student {
public:
    int roll;
    string name;
    string dept;
};

void addStudent() {
    Student s;
    ofstream file("students.txt", ios::app);

    cout << "\nEnter Name: ";
    cin >> s.name;

    cout << "Enter Roll No: ";
    cin >> s.roll;

    cout << "Enter Department: ";
    cin >> s.dept;

    file << s.roll << " " << s.name << " " << s.dept << endl;

    file.close();

    cout << "\n✔ Student Added Successfully!\n";
}

void displayStudents() {
    Student s;
    ifstream file("students.txt");

    cout << "\n===== STUDENT LIST =====\n";

    while (file >> s.roll >> s.name >> s.dept) {
        cout << "Roll: " << s.roll
             << " | Name: " << s.name
             << " | Dept: " << s.dept << endl;
    }

    file.close();
}

void searchStudent() {
    Student s;
    ifstream file("students.txt");

    int roll;
    bool found = false;

    cout << "\nEnter Roll No to Search: ";
    cin >> roll;

    while (file >> s.roll >> s.name >> s.dept) {
        if (s.roll == roll) {
            cout << "\n✔ Student Found!\n";
            cout << "Roll: " << s.roll << endl;
            cout << "Name: " << s.name << endl;
            cout << "Dept: " << s.dept << endl;
            found = true;
            break;
        }
    }

    if (!found)
        cout << "\n❌ Student Not Found\n";

    file.close();
}

void deleteStudent() {
    Student s;
    ifstream file("students.txt");
    ofstream temp("temp.txt");

    int roll;
    bool found = false;

    cout << "\nEnter Roll No to Delete: ";
    cin >> roll;

    while (file >> s.roll >> s.name >> s.dept) {
        if (s.roll != roll) {
            temp << s.roll << " " << s.name << " " << s.dept << endl;
        } else {
            found = true;
        }
    }

    file.close();
    temp.close();

    remove("students.txt");
    rename("temp.txt", "students.txt");

    if (found)
        cout << "\n✔ Student Deleted Successfully\n";
    else
        cout << "\n❌ Student Not Found\n";
}

void updateStudent() {
    Student s;
    ifstream file("students.txt");
    ofstream temp("temp.txt");

    int roll;
    bool found = false;

    cout << "\nEnter Roll No to Update: ";
    cin >> roll;

    while (file >> s.roll >> s.name >> s.dept) {
        if (s.roll == roll) {
            found = true;

            cout << "Enter New Name: ";
            cin >> s.name;

            cout << "Enter New Department: ";
            cin >> s.dept;

            temp << s.roll << " " << s.name << " " << s.dept << endl;
        } else {
            temp << s.roll << " " << s.name << " " << s.dept << endl;
        }
    }

    file.close();
    temp.close();

    remove("students.txt");
    rename("temp.txt", "students.txt");

    if (found)
        cout << "\n✔ Student Updated Successfully\n";
    else
        cout << "\n❌ Student Not Found\n";
}

int main() {
    int choice;

    do {
        cout << "\n==============================";
        cout << "\n STUDENT MANAGEMENT SYSTEM";
        cout << "\n==============================";
        cout << "\n1. Add Student";
        cout << "\n2. Display Students";
        cout << "\n3. Search Student";
        cout << "\n4. Update Student";
        cout << "\n5. Delete Student";
        cout << "\n6. Exit";

        cout << "\nEnter choice: ";
        cin >> choice;

        switch(choice) {
            case 1: addStudent(); break;
            case 2: displayStudents(); break;
            case 3: searchStudent(); break;
            case 4: updateStudent(); break;
            case 5: deleteStudent(); break;
            case 6: cout << "\nExiting...\n"; break;
            default: cout << "\nInvalid Choice!\n";
        }

    } while(choice != 6);

    return 0;
}