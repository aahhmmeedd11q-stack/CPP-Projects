#include <iostream>
#include <string>
#include <vector>
#include <iomanip>

using namespace std;

class Person {
protected:
    string name;
    int id;

public:
    Person(string name, int id) : name(name), id(id) {}
    virtual ~Person() = default;

    int getId() const { return id; }
    string getName() const { return name; }
    virtual void display() const = 0;
};

class Student : public Person {
private:
    double gpa;

public:
    Student(string name, int id, double gpa)
        : Person(name, id), gpa(gpa) {}

    void setGpa(double newGpa) {
        if (newGpa >= 0.0 && newGpa <= 4.0) {
            gpa = newGpa;
        }
    }

    double getGpa() const { return gpa; }

    void display() const override {
        cout << "ID: " << id
             << " | Name: " << name
             << " | GPA: " << fixed << setprecision(2) << gpa << "\n";
    }
};

class StudentManager {
private:
    vector<Student> students;

public:
    void addStudent(const Student& s) {
        students.push_back(s);
    }

    void printAll() const {
        if (students.empty()) {
            cout << "No students found.\n";
            return;
        }
        for (const auto& s : students) {
            s.display();
        }
    }

    const Student* findById(int id) const {
        for (const auto& s : students) {
            if (s.getId() == id) {
                return &s;
            }
        }
        return nullptr;
    }
};

int main() {
    StudentManager manager;
    manager.addStudent(Student("Ali Kareem", 1, 3.45));
    manager.addStudent(Student("Sara Ahmed", 2, 3.80));

    cout << "--- All Students ---\n";
    manager.printAll();

    int searchId = 2;
    cout << "\n--- Search ID " << searchId << " ---\n";
    if (const Student* found = manager.findById(searchId)) {
        found->display();
    } else {
        cout << "Not found.\n";
    }

    return 0;
}