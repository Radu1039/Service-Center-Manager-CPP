#pragma once
#include "employee.h"

class Receptionist : public Employee
{
protected:
	vector<int> requestIDs;

public:
	Receptionist(const string &, const string &, const string &, const string &, const Date &, const vector<int> & = {});
	void addRequest(const int);
	void displayDetails(ostream &) const override;
	int getRequestCount() const; /// for load balancing
	string getRole() const;
};