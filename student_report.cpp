#include <iostream>
#include <fstream>
#include <vector>
#include <iomanip>
#include <cstring>
using namespace std;

const int NUM_SUBJECTS = 3;
const string SUBJECTS[NUM_SUBJECTS] = {"Math", "Science", "English"};
const string DATA_FILE = "students.dat";

class Student {
    int rollNo;
    char name[50];
    int marks[NUM_SUBJECTS];
    char grade;

    void calculateGrade() {
        float avg = 0.0;
        for (int i = 0; i < NUM_SUBJECTS; ++i) avg += marks[i];
        avg /= NUM_SUBJECTS;

        if (avg >= 90)      grade = 'A';
        else if (avg >= 80) grade = 'B';
        else if (avg >= 70) grade = 'C';
        else if (avg >= 60) grade = 'D';
        else                grade = 'F';
    }

public:
    Student() {
        rollNo = 0;
        memset(name, 0, sizeof(name));
        memset(marks, 0, sizeof(marks));
        grade = 'F';
    }

    void input() {
        cout << "Enter roll number: ";
        cin >> rollNo;
        cin.ignore();
        cout << "Enter name: ";
        cin.getline(name, 50);

        for (int i = 0; i < NUM_SUBJECTS; ++i) {
            do {
                cout << "Enter marks for " << SUBJECTS[i] << " (0-100): ";
                cin >> marks[i];
            } while (marks[i] < 0 || marks[i] > 100);
        }
        calculateGrade();
    }

    void display() const {
        cout << setw(5) << rollNo
             << setw(15) << name;
        for (int i = 0; i < NUM_SUBJECTS; ++i)
            cout << setw(8) << marks[i];
        cout << setw(8) << getAverage()
             << setw(6) << grade << endl;
    }

    int getRollNo() const { return rollNo; }

    float getAverage() const {
        float sum = 0;
        for (int i = 0; i < NUM_SUBJECTS; ++i)
            sum += marks[i];
        return sum / NUM_SUBJECTS;
    }

    void update() {
        cout << "Updating information for roll no: " << rollNo << endl;
        cin.ignore();
        cout << "Enter new name: ";
        cin.getline(name, 50);
        for (int i = 0; i < NUM_SUBJECTS; ++i) {
            do {
                cout << "Enter new marks for " << SUBJECTS[i] << " (0-100): ";
                cin >> marks[i];
            } while (marks[i] < 0 || marks[i] > 100);
        }
        calculateGrade();
    }
};

void addStudent() {
    ofstream fout(DATA_FILE, ios::binary | ios::app);
    Student s;
    s.input();
    fout.write(reinterpret_cast<char*>(&s), sizeof(s));
    fout.close();
    cout << "Student record added successfully.\n";
}

void displayAll() {
    ifstream fin(DATA_FILE, ios::binary);
    if (!fin) {
        cout << "No records found.\n";
        return;
    }

    cout << setw(5) << "Roll" << setw(15) << "Name";
    for (int i = 0; i < NUM_SUBJECTS; ++i)
        cout << setw(8) << SUBJECTS[i];
    cout << setw(8) << "Avg" << setw(6) << "Grade" << endl;
    cout << "--------------------------------------------------------\n";

    Student s;
    while (fin.read(reinterpret_cast<char*>(&s), sizeof(s))) {
        s.display();
    }
    fin.close();
}

void searchStudent() {
    cout << "Enter roll number to search: ";
    int rno; cin >> rno;
    ifstream fin(DATA_FILE, ios::binary);
    Student s;
    bool found = false;
    while (fin.read(reinterpret_cast<char*>(&s), sizeof(s))) {
        if (s.getRollNo() == rno) {
            s.display();
            found = true;
        }
    }
    fin.close();
    if (!found)
        cout << "Record not found.\n";
}

void modifyStudent() {
    cout << "Enter roll number to modify: ";
    int rno; cin >> rno;
    fstream file(DATA_FILE, ios::binary | ios::in | ios::out);
    Student s;
    bool found = false;
    while (file.read(reinterpret_cast<char*>(&s), sizeof(s))) {
        if (s.getRollNo() == rno) {
            int pos = file.tellg() - static_cast<int>(sizeof(s));
            s.display();
            s.update();
            file.seekp(pos);
            file.write(reinterpret_cast<char*>(&s), sizeof(s));
            found = true;
            cout << "Record updated.\n";
            break;
        }
    }
    file.close();
    if (!found)
        cout << "Record not found.\n";
}

void deleteStudent() {
    cout << "Enter roll number to delete: ";
    int rno; cin >> rno;
    ifstream fin(DATA_FILE, ios::binary);
    ofstream fout("temp.dat", ios::binary);
    Student s;
    bool found = false;
    while (fin.read(reinterpret_cast<char*>(&s), sizeof(s))) {
        if (s.getRollNo() == rno)
            found = true;
        else
            fout.write(reinterpret_cast<char*>(&s), sizeof(s));
    }
    fin.close(); fout.close();
    remove(DATA_FILE.c_str());
    rename("temp.dat", DATA_FILE.c_str());
    if (found)
        cout << "Record deleted.\n";
    else
        cout << "Record not found.\n";
}

int main() {
    int choice;
    do {
        cout << "\n=== Student Report Card Management System ===\n";
        cout << "1. Add Student Record\n";
        cout << "2. Display All Records\n";
        cout << "3. Search by Roll Number\n";
        cout << "4. Modify Record\n";
        cout << "5. Delete Record\n";
        cout << "6. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;
        cin.ignore();

        switch (choice) {
            case 1: addStudent(); break;
            case 2: displayAll(); break;
            case 3: searchStudent(); break;
            case 4: modifyStudent(); break;
            case 5: deleteStudent(); break;
            case 6: cout << "Exiting...\n"; break;
            default: cout << "Invalid choice. Try again.\n";
        }
    } while (choice != 6);
    return 0;
}