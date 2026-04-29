#include <iostream>
#include <vector>
#include <string>
using namespace std;

class Employee {
private:
    int id;
    string name;
    string email;

public:
    Employee() : id(0), name(""), email("") {}

    Employee(int id, string name, string email)
        : id(id), name(name), email(email) {}

    void setId(int id) {
        this->id = id;
    }

    void setName(string name) {
        this->name = name;
    }

    void setEmail(string email) {
        this->email = email;
    }

    int getId() const {
        return id;
    }

    string getName() const {
        return name;
    }

    string getEmail() const {
        return email;
    }
};


class EmployeeView {
public:
    void printEmployeeDetails(const Employee& employee) {
        cout << "\n===== Employee Details =====\n";
        cout << "ID    : " << employee.getId() << endl;
        cout << "Name  : " << employee.getName() << endl;
        cout << "Email : " << employee.getEmail() << endl;
        cout << "============================\n";
    }

    void printAllEmployees(const vector<Employee>& employees) {
        if (employees.empty()) {
            cout << "\nNo employees found.\n";
            return;
        }

        cout << "\n========= Employees List =========\n";
        for (const auto& emp : employees) {
            cout << "ID: " << emp.getId()
                 << " | Name: " << emp.getName()
                 << " | Email: " << emp.getEmail() << endl;
        }
        cout << "==================================\n";
    }
};


class EmployeeController {
private:
    vector<Employee> employees;
    EmployeeView view;

public:
    void addEmployee(int id, string name, string email) {
        employees.push_back(Employee(id, name, email));
        cout << "Employee added successfully.\n";
    }

    void updateEmployee(int id) {
        for (auto& emp : employees) {
            if (emp.getId() == id) {
                string newName, newEmail;

                cout << "Enter new name: ";
                cin.ignore();
                getline(cin, newName);

                cout << "Enter new email: ";
                getline(cin, newEmail);

                emp.setName(newName);
                emp.setEmail(newEmail);

                cout << "Employee updated successfully.\n";
                return;
            }
        }

        cout << "Employee not found.\n";
    }

    void displayEmployee(int id) {
        for (const auto& emp : employees) {
            if (emp.getId() == id) {
                view.printEmployeeDetails(emp);
                return;
            }
        }

        cout << "Employee not found.\n";
    }

    void displayAllEmployees() {
        view.printAllEmployees(employees);
    }
};


int main() {
    EmployeeController controller;

    int choice;

    do {
        cout << "\n====== Employee MVC App ======\n";
        cout << "1. Add Employee\n";
        cout << "2. Edit Employee\n";
        cout << "3. Display One Employee\n";
        cout << "4. Display All Employees\n";
        cout << "5. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
        case 1: {
            int id;
            string name, email;

            cout << "Enter ID: ";
            cin >> id;

            cout << "Enter Name: ";
            cin.ignore();
            getline(cin, name);

            cout << "Enter Email: ";
            getline(cin, email);

            controller.addEmployee(id, name, email);
            break;
        }

        case 2: {
            int id;
            cout << "Enter Employee ID to edit: ";
            cin >> id;
            controller.updateEmployee(id);
            break;
        }

        case 3: {
            int id;
            cout << "Enter Employee ID to display: ";
            cin >> id;
            controller.displayEmployee(id);
            break;
        }

        case 4:
            controller.displayAllEmployees();
            break;

        case 5:
            cout << "Exiting program...\n";
            break;

        default:
            cout << "Invalid choice. Try again.\n";
        }

    } while (choice != 5);

    return 0;
}
