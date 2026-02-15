#pragma once
#include "employee.h"
#include "request.h"
#include "technician.h"
#include <fstream>
#include <algorithm>
#include <iostream>

class Supervisor : public Employee
{
private:
	int generatedReportsCount = 0;

public:
	float getSalary() const override;
	Supervisor(const string &, const string &, const string &, const string &, const Date &);
	void displayDetails(ostream &) const override;
	int getReportCount() const; /// for load balancing
	void generateTopSalaries(const vector<shared_ptr<Employee>> &);
	void generateLongestRepairTech(const vector<shared_ptr<Request>> &);
	void generateSortedPendingRequests(const vector<shared_ptr<Request>> &);
	string getRole() const;
};