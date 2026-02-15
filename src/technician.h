#pragma once
#include "employee.h"
#include "request.h"
#include <map>

class Technician : public Employee
{
protected:
	multimap<string, string> specialties;
	float repairRevenue = 0.0f;
	vector<shared_ptr<Request>> activeRequests;
	int totalWorkHistory = 0;

public:
	Technician(const string &, const string &, const string &, const string &, const Date &, const multimap<string, string> &);
	float getSalary() const override;
	void addSpecialty(const string &, const string &);
	void displayDetails(ostream &) const override;
	bool canRepair(const string &, const string &) const;
	vector<shared_ptr<Request>> processTimeStep();
	bool hasCapacity() const;
	int getHistoricalLoad() const; /// for load balancing
	void assignRequest(shared_ptr<Request>);
	string getRole() const;
};