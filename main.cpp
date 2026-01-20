#define PICOBENCH_IMPLEMENT_WITH_MAIN
#include "MemoryPool.h"
#include <vector>
#include "picobench.h"

struct Employee {
  std::string name;
  int age;
  int salary;
  int id;
};

constexpr auto employeeCount{10000};

int getId() {
  static int i{};
  return ++i;
}

// Test allocation + deallocation
static void memory_pool(picobench::state& s) {
  MemoryPool<Employee, employeeCount> employeePool;
  
  for (auto _ : s) {
    Employee* emp = employeePool.construct("Test", 19, 20000, getId());
    employeePool.destroy(emp);
  }
}
PICOBENCH(memory_pool);

static void manual_alloc(picobench::state& s) {
  for (auto _ : s) {
    Employee* emp = new Employee{"Test", 19, 20000, getId()};
    delete emp;
  }
}
PICOBENCH(manual_alloc);
