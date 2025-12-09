/* 
   Author: Marvin Mcculler
   Course: CSC 222 - Object-Oriented Programming
   Assignment: Encapsulated Exceptions + Factory Workers Project
   Description:
       Program demonstrates custom exception classes, 
       encapsulated exceptions, and menu-driven employee creation.
*/

#include <iostream>
#include <string>
#include <vector>
#include <limits>

using namespace std;

// ===================== Employee =========================
class Employee {
public:
    // Encapsulated exception class
    class InvalidEmployeeNumber { };

protected:
    string name;
    int number;
    string hireDate;

public:
    Employee(string n = "", int num = 0, string hire = "")
        : name(n), number(0), hireDate(hire)
    {
        setNumber(num);
    }

    void setName(const string& n) { name = n; }
    void setHireDate(const string& h) { hireDate = h; }

    void setNumber(int num) {
        if (num < 0 || num > 9999) {
            throw InvalidEmployeeNumber();
        }
        number = num;
    }

    string getName() const { return name; }
    int getNumber() const { return number; }
    string getHireDate() const { return hireDate; }

    virtual void print() const {
        cout << "Name: " << name << '\n';
        cout << "Number: " << number << '\n';
        cout << "Hire Date: " << hireDate << '\n';
    }

    virtual ~Employee() {}
};

// ===================== ProductionWorker =================
class ProductionWorker : public Employee {
public:
    class InvalidShift { };
    class InvalidPayRate { };

private:
    int shift;          
    double payRate;     

public:
    ProductionWorker(string n = "", int num = 0, string hire = "",
                     int s = 1, double rate = 0.0)
        : Employee(n, num, hire), shift(1), payRate(0.0)
    {
        setShift(s);
        setPayRate(rate);
    }

    void setShift(int s) {
        if (s != 1 && s != 2) {
            throw InvalidShift();
        }
        shift = s;
    }

    void setPayRate(double r) {
        if (r < 0.0) {
            throw InvalidPayRate();
        }
        payRate = r;
    }

    int getShift() const { return shift; }
    double getPayRate() const { return payRate; }

    virtual void print() const override {
        cout << "=== Production Worker ===\n";
        Employee::print();
        cout << "Shift: " << (shift == 1 ? "Day" : "Night") << '\n';
        cout << "Hourly Pay Rate: " << payRate << '\n';
    }
};

// ===================== ShiftSupervisor ==================
class ShiftSupervisor : public Employee {
private:
    double annualSalary;
    double productionBonus;

public:
    ShiftSupervisor(string n = "", int num = 0, string hire = "",
                    double salary = 0.0, double bonus = 0.0)
        : Employee(n, num, hire), annualSalary(salary), productionBonus(bonus) {}

    virtual void print() const override {
        cout << "=== Shift Supervisor ===\n";
        Employee::print();
        cout << "Annual Salary: " << annualSalary << '\n';
        cout << "Production Bonus: " << productionBonus << '\n';
    }
};

// ===================== TeamLeader =======================
class TeamLeader : public ProductionWorker {
private:
    double monthlyBonus;
    int requiredTrainingHours;
    int attendedTrainingHours;

public:
    TeamLeader(string n = "", int num = 0, string hire = "",
               int shift = 1, double payRate = 0.0,
               double bonus = 0.0, int requiredHours = 0, int attendedHours = 0)
        : ProductionWorker(n, num, hire, shift, payRate),
          monthlyBonus(bonus),
          requiredTrainingHours(requiredHours),
          attendedTrainingHours(attendedHours) {}

    virtual void print() const override {
        cout << "=== Team Leader ===\n";
        Employee::print();
        cout << "Shift: " << (getShift() == 1 ? "Day" : "Night") << '\n';
        cout << "Hourly Pay Rate: " << getPayRate() << '\n';
        cout << "Monthly Bonus: " << monthlyBonus << '\n';
        cout << "Required Training Hours: " << requiredTrainingHours << '\n';
        cout << "Attended Training Hours: " << attendedTrainingHours << '\n';
    }
};

// ========= Helper Functions (input validation, etc.) =========

void clearInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

void inputCommonEmployeeData(Employee &e) {
    string name, hireDate;
    int number;

    cout << "Enter employee name: ";
    getline(cin, name);
    e.setName(name);

    while (true) {
        cout << "Enter employee number (0-9999): ";
        if (!(cin >> number)) {
            cout << "Invalid input. Enter a whole number.\n";
            clearInput();
            continue;
        }
        try {
            e.setNumber(number);
            clearInput();
            break;
        } catch (const Employee::InvalidEmployeeNumber &) {
            cout << "Error: Number must be 0-9999.\n";
        }
    }

    cout << "Enter hire date: ";
    getline(cin, hireDate);
    e.setHireDate(hireDate);
}

ProductionWorker* createProductionWorker() {
    ProductionWorker *pw = new ProductionWorker();
    cout << "\nCreating Production Worker...\n";
    inputCommonEmployeeData(*pw);

    int shift;
    double rate;

    while (true) {
        cout << "Enter shift (1 = day, 2 = night): ";
        if (!(cin >> shift)) {
            cout << "Invalid input.\n";
            clearInput();
            continue;
        }
        try {
            pw->setShift(shift);
            clearInput();
            break;
        } catch (const ProductionWorker::InvalidShift &) {
            cout << "Error: Must be 1 or 2.\n";
        }
    }

    while (true) {
        cout << "Enter hourly pay rate: ";
        if (!(cin >> rate)) {
            cout << "Invalid input.\n";
            clearInput();
            continue;
        }
        try {
            pw->setPayRate(rate);
            clearInput();
            break;
        } catch (const ProductionWorker::InvalidPayRate &) {
            cout << "Error: Rate cannot be negative.\n";
        }
    }

    cout << "Production Worker created.\n\n";
    return pw;
}

ShiftSupervisor* createShiftSupervisor() {
    ShiftSupervisor *ss = new ShiftSupervisor();
    cout << "\nCreating Shift Supervisor...\n";
    inputCommonEmployeeData(*ss);

    double salary, bonus;

    cout << "Enter annual salary: ";
    while (!(cin >> salary)) {
        cout << "Invalid input.\n";
        clearInput();
    }

    cout << "Enter production bonus: ";
    while (!(cin >> bonus)) {
        cout << "Invalid input.\n";
        clearInput();
    }
    clearInput();

    *ss = ShiftSupervisor(ss->getName(), ss->getNumber(), ss->getHireDate(), salary, bonus);

    cout << "Shift Supervisor created.\n\n";
    return ss;
}

TeamLeader* createTeamLeader() {
    TeamLeader *tl = new TeamLeader();
    cout << "\nCreating Team Leader...\n";
    inputCommonEmployeeData(*tl);

    int shift, reqHours, attHours;
    double rate, bonus;

    while (true) {
        cout << "Enter shift (1 or 2): ";
        if (!(cin >> shift)) {
            clearInput();
            continue;
        }
        try {
            tl->setShift(shift);
            clearInput();
            break;
        } catch (...) {
            cout << "Invalid shift.\n";
        }
    }

    while (true) {
        cout << "Enter hourly rate: ";
        if (!(cin >> rate)) {
            clearInput();
            continue;
        }
        try {
            tl->setPayRate(rate);
            clearInput();
            break;
        } catch (...) {
            cout << "Rate can't be negative.\n";
        }
    }

    cout << "Enter monthly bonus: ";
    while (!(cin >> bonus)) { clearInput(); }

    cout << "Enter required training hours: ";
    while (!(cin >> reqHours)) { clearInput(); }

    cout << "Enter attended training hours: ";
    while (!(cin >> attHours)) { clearInput(); }
    clearInput();

    *tl = TeamLeader(tl->getName(), tl->getNumber(), tl->getHireDate(),
                     shift, rate, bonus, reqHours, attHours);

    cout << "Team Leader created.\n\n";
    return tl;
}

// ========================= MAIN =========================

int main() {
    vector<Employee*> employees;
    int choice;

    do {
        cout << "===== Factory Worker Menu =====\n";
        cout << "1. Add Production Worker\n";
        cout << "2. Add Shift Supervisor\n";
        cout << "3. Add Team Leader\n";
        cout << "4. Display All Employees\n";
        cout << "5. Quit\n";
        cout << "Enter choice: ";

        if (!(cin >> choice)) {
            cout << "Invalid choice.\n";
            clearInput();
            continue;
        }
        clearInput();

        switch (choice) {
            case 1: employees.push_back(createProductionWorker()); break;
            case 2: employees.push_back(createShiftSupervisor()); break;
            case 3: employees.push_back(createTeamLeader()); break;
            case 4:
                cout << "\n===== Employee List =====\n";
                for (size_t i = 0; i < employees.size(); i++) {
                    cout << "\nEmployee #" << (i + 1) << ":\n";
                    employees[i]->print();
                }
                cout << '\n';
                break;
            case 5:
                cout << "Goodbye!\n";
                break;
            default:
                cout << "Invalid selection.\n";
        }
    } while (choice != 5);

    for (auto* e : employees) delete e;

    return 0;
}