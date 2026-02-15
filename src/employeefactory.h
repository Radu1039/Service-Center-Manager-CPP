#pragma once
#include "employee.h"
#include "receptionist.h"
#include "technician.h"
#include "supervisor.h"
#include <memory>
#include <string>
#include <vector>
#include <map>
#include <sstream>

using namespace std;

class EmployeeFactory /// Simple Factory: https://refactoring.guru/design-patterns/factory-comparison
{
private:
	static multimap<string, string> parseSpecialties(const string &);

public:
	static shared_ptr<Employee> createEmployee(const string &, const string &, const string &, const string &, const string &, const Date &, const string &);
};