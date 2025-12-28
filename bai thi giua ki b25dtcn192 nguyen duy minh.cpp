#include <iostream>
#include <vector>
#include <string>
#include <limits>

using namespace std;

/* =========================
   CLASS EMPLOYEE
   ========================= */
class Employee {
private:
    int id;
    string name;
    float salary;

public:
    Employee() {
        id = 0;
        name = "";
        salary = 0;
    }

    Employee(int id, string name, float salary) {
        this->id = id;
        this->name = name;
        this->salary = salary;
    }

    void input(int id) {
        this->id = id;

        // Input name (not empty)
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        do {
            cout << "Nhap ten nhan vien (khong de trong): ";
            getline(cin, name);
            if (name.empty()) {
                cout << "Ten khong duoc de trong!\n";
            }
        } while (name.empty());

        // Input salary (>0)
        do {
            cout << "Nhap luong (>0): ";
            cin >> salary;

            if (cin.fail() || salary <= 0) {
                cout << "Luong khong hop le!\n";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            }
        } while (salary <= 0);
    }

    void printInfo() {
        cout << "ID: " << id
             << " - Ten: " << name
             << " - Luong: " << salary << endl;
    }

    int getId() {
        return id;
    }

    void setSalary(float salary) {
        this->salary = salary;
    }
};

/* =========================
   CLASS EMPLOYEE MANAGER
   ========================= */
class EmployeeManager {
private:
    vector<Employee> list;
    int nextId;

    void clearInput() {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    int inputInt(const string &msg) {
        int x;
        do {
            cout << msg;
            cin >> x;
            if (cin.fail()) {
                cout << "Gia tri khong hop le!\n";
                clearInput();
            }
        } while (cin.fail());
        return x;
    }

public:
    EmployeeManager() {
        nextId = 3001;
    }

    void addEmployee() {
        Employee e;
        e.input(nextId);
        list.push_back(e);
        nextId++;
        cout << "Them nhan vien thanh cong!\n";
    }

    void showAll() {
        if (list.empty()) {
            cout << "Danh sach rong!\n";
            return;
        }

        for (int i = 0; i < list.size(); i++) {
            list[i].printInfo();
        }
    }

    void updateSalaryById() {
        int id = inputInt("Nhap ma nhan vien: ");
        float newSalary;

        for (int i = 0; i < list.size(); i++) {
            if (list[i].getId() == id) {
                do {
                    cout << "Nhap luong moi (>0): ";
                    cin >> newSalary;

                    if (cin.fail() || newSalary <= 0) {
                        cout << "Luong khong hop le!\n";
                        clearInput();
                    }
                } while (newSalary <= 0);

                list[i].setSalary(newSalary);
                cout << "Cap nhat luong thanh cong!\n";
                return;
            }
        }
        cout << "Khong tim thay nhan vien!\n";
    }

    void deleteById() {
        int id = inputInt("Nhap ma nhan vien can xoa: ");
        char confirm;

        for (int i = 0; i < list.size(); i++) {
            if (list[i].getId() == id) {
                cout << "Ban chac chan muon xoa? (y/n): ";
                cin >> confirm;

                if (confirm == 'y' || confirm == 'Y') {
                    list.erase(list.begin() + i);
                    cout << "Xoa nhan vien thanh cong!\n";
                } else {
                    cout << "Da huy thao tac xoa.\n";
                }
                return;
            }
        }
        cout << "Khong tim thay nhan vien!\n";
    }

    void menu() {
        int choice;

        do {
            cout << "\n----- MENU -----\n";
            cout << "1. Them nhan vien\n";
            cout << "2. Hien thi danh sach\n";
            cout << "3. Cap nhat luong\n";
            cout << "4. Xoa nhan vien\n";
            cout << "5. Thoat\n";
            cout << "----------------\n";

            choice = inputInt("Chon: ");

            switch (choice) {
                case 1: addEmployee(); break;
                case 2: showAll(); break;
                case 3: updateSalaryById(); break;
                case 4: deleteById(); break;
                case 5: cout << "Thoat chuong trinh.\n"; break;
                default: cout << "Lua chon khong hop le!\n";
            }
        } while (choice != 5);
    }
};

/* =========================
   MAIN
   ========================= */
int main() {
    EmployeeManager manager;
    manager.menu();
    return 0;
}

