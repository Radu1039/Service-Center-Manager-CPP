#include "supervisor.h"

float Supervisor::getSalary() const
{
	float salary = Employee::getSalary();
	salary += 0.2f * baseSalary;
	return salary;
}

Supervisor::Supervisor(const string &newFirstName, const string &newLastName, const string &newPIN, const string &newResidence, const Date &newHiringDate) : Employee(newFirstName, newLastName, newPIN, newResidence, newHiringDate) {}

void Supervisor::displayDetails(ostream &dev) const
{
	Employee::displayDetails(dev);
	dev << "Role, Supervisor" << endl;
}

int Supervisor::getReportCount() const
{
	return generatedReportsCount;
}

string Supervisor::getRole() const
{
	return "Supervisor";
}

void Supervisor::generateTopSalaries(const vector<shared_ptr<Employee>> &employees)
{
	generatedReportsCount++;
	cout << "\n[Supervisor " << getFullName() << "] generates Top Salaries Report..." << endl;
	ofstream f("reports/topsalaries.csv");
	f << "Last Name First Name, Role, Salary\n";
	vector<shared_ptr<Employee>> sortedEmployees = employees;
	sort(sortedEmployees.begin(), sortedEmployees.end(), [](const shared_ptr<Employee> &a, const shared_ptr<Employee> &b)
		 {
		if(abs(a->getSalary()-b->getSalary())>0.01)
			return a->getSalary() > b->getSalary();
		return a->getFullName() < b->getFullName(); });
	int top = min((int)sortedEmployees.size(), 3);
	for (int i = 0; i < top; i++)
		f << sortedEmployees[i]->getFullName() << "," << sortedEmployees[i]->getRole() << "," << sortedEmployees[i]->getSalary() << "\n";
	f.close();
	cout << "->Top Salaries Report succesfully generated" << endl;
}

void Supervisor::generateLongestRepairTech(const vector<shared_ptr<Request>> &requests)
{
	generatedReportsCount++;
	cout << "\n[Supervisor " << getFullName() << "] generates Longest Repair Report..." << endl;
	ofstream f("reports/longestrepair.csv");
	f << "Category, Value\n";
	shared_ptr<Request> maxReq = nullptr;
	int maxDur = -1;
	for (const auto &req : requests)
		if (req->getDuration() > maxDur)
		{
			maxDur = req->getDuration();
			maxReq = req;
		}
	if (maxReq != nullptr)
	{
		shared_ptr<Technician> tech = maxReq->getAssignedTechnician();
		if (tech != nullptr)
		{
			f << "--- Request Details ---\n";
			f << "Request ID, " << maxReq->getID() << "\n";
			f << "Appliance, " << maxReq->getAppliance()->getType() << " " << maxReq->getAppliance()->getBrand() << "\n";
			f << "Repair Price, " << maxReq->getPrice() << "\n";

			f << "--- Technician Details ---\n";
			tech->displayDetails(f);
		}
		else
			f << "ERROR, Request exists but technician was deleted from memory\n";
	}
	else
		f << "Info, No request in database";
	f.close();
	cout << " -> Longest Repair report succesfully generated" << endl;
}

void Supervisor::generateSortedPendingRequests(const vector<shared_ptr<Request>> &requests)
{
	generatedReportsCount++;
	cout << "\n[Supervisor " << getFullName() << "] generates Remaining Pending Requests Report..." << endl;
	ofstream f("reports/pendingrequests.csv");
	f << "Type,Brand,Model,ID\n";

	vector<shared_ptr<Request>> sortedPend = requests;
	sort(sortedPend.begin(), sortedPend.end(), [](const shared_ptr<Request> &a, const shared_ptr<Request> &b)
		 {
		string typeA = a->getAppliance()->getType();
		string typeB = b->getAppliance()->getType();
		string brandA = a->getAppliance()->getBrand();
		string brandB = b->getAppliance()->getBrand();
		string modelA = a->getAppliance()->getModel();
		string modelB = b->getAppliance()->getModel();
		if(typeA!=typeB)
			return typeA<typeB;
		else if(brandA!=brandB)
			return brandA<brandB;
		return modelA<modelB; });
	for (const auto &req : sortedPend)
		f << req->getAppliance()->getType() << "," << req->getAppliance()->getBrand() << "," << req->getAppliance()->getModel() << "," << req->getID() << "\n";
	f.close();
	cout << "-> Pending Request Report succesfully generated" << endl;
}