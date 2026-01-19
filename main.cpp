#include <iostream>
#include "MemoryPool.h"
#include <vector>

struct Employee{
    std::string name;
    int age;
    int salary;
    int id;
};
constexpr auto employeeCount {50};


int main() {
    MemoryPool<Employee, employeeCount> employeePool;
    std::vector<Employee*> employees;

    for (int i {0}; i < employeeCount; ++i) {
        employees.emplace_back(employeePool.construct("Ryu", 19, 20000, i + 1));
    }

    for (const auto employee: employees) {
        std::cout << "Employee " << employee->id << '\n';
    }

    return 0;
}