#pragma once
#include "employee.h"
#include "receptionist.h"
#include "technician.h"
#include "supervisor.h"
#include "appliance.h"
#include "fridge.h"
#include "tv.h"
#include "washingmachine.h"
#include "request.h"
#include "appliancefactory.h"
#include "employeefactory.h"
#include <algorithm>
#include <sstream>

class Service
{
private:
	int currentTime = 0;
	vector<shared_ptr<Employee>> employees;

	vector<shared_ptr<Appliance>> catalog;

	vector<shared_ptr<Request>> pendingRequests;

	vector<shared_ptr<Request>> completedRequests;

	vector<shared_ptr<Request>> rejectedRequests;

	void assignPendingRequests();
	Supervisor *getBestSupervisor() const;
	Service() {}

public:
	void addEmployee(shared_ptr<Employee>);
	void removeEmployee(const int);
	void editEmployee(const int, const string &, const string &, const string &, const string &, const string &);
	void functionalService() const;
	void displayByPIN(const string &) const;
	void displayEmployeeList() const;
	void addCatalogItem(shared_ptr<Appliance>);
	void removeCatalogItem(shared_ptr<Appliance>);
	void displayCompletedRequests() const;
	void displayFailedRepairs() const;
	void addRequest(shared_ptr<Request>);
	void runSimulationStep();
	void reportTopSalaries() const;
	void reportLongestRepair() const;
	void reportPendingRequests() const;
	void loadEmployeesFromFile(const string &);
	void loadRequestFromFile(const string &);

	Service(const Service &) = delete;
	Service &operator=(const Service &) = delete;
	static Service &getInstance();
};