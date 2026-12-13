// Hospital Management System - CBS OOPs Assignment
#include <iostream>
#include <string>
#include <vector>
using namespace std;

// Base class: general details of any person
class Person {
protected:                      // accessible in derived classes only
    string name;
    int age;
public:
    Person(string n = "", int a = 0) : name(n), age(a) {}   // constructor
    virtual void show() const {                              // virtual -> can be overridden
        cout << "Name: " << name << ", Age: " << age;
    }
    virtual ~Person() {}
};

// Derived class: a Patient is a Person with an ID and a disease
class Patient : public Person {
private:                        // encapsulation: data hidden from outside
    int id;
    string disease;
public:
    Patient(int i, string n, int a, string d) : Person(n, a), id(i), disease(d) {}
    int getId() const { return id; }                         // controlled access
    void show() const override {                             // function overriding
        cout << "ID: " << id << ", ";
        Person::show();
        cout << ", Disease: " << disease << endl;
    }
};

// Hospital class hides the patient list (data abstraction)
class Hospital {
    vector<Patient> patients;
public:
    void addPatient() {
        int id, age; string name, disease;
        cout << "Enter ID: ";            cin >> id;
        for (const Patient &p : patients)                    // avoid duplicate IDs
            if (p.getId() == id) { cout << "ID already exists!\n"; return; }
        cout << "Enter name: ";          cin.ignore(); getline(cin, name);
        cout << "Enter age: ";           cin >> age;
        cout << "Enter disease: ";       cin.ignore(); getline(cin, disease);
        patients.push_back(Patient(id, name, age, disease)); // create object
        cout << "Patient added successfully.\n";
    }
    void displayAll() const {
        if (patients.empty()) { cout << "No patients found.\n"; return; }
        for (const Patient &p : patients) {
            const Person &ref = p;     // base reference -> Patient::show() runs (polymorphism)
            ref.show();
        }
    }
    void searchPatient() const {
        int id; cout << "Enter ID to search: "; cin >> id;
        for (const Patient &p : patients)
            if (p.getId() == id) { cout << "Patient found:\n"; p.show(); return; }
        cout << "Patient not found.\n";
    }
};

int main() {
    Hospital h;
    int choice;
    do {
        cout << "\n--- Hospital Management System ---\n"
             << "1. Add Patient\n2. Display All Patients\n3. Search Patient by ID\n4. Exit\n"
             << "Enter choice: ";
        cin >> choice;
        switch (choice) {
            case 1: h.addPatient();    break;
            case 2: h.displayAll();    break;
            case 3: h.searchPatient(); break;
            case 4: cout << "Thank you!\n"; break;
            default: cout << "Invalid choice!\n";
        }
    } while (choice != 4);
    return 0;
}
