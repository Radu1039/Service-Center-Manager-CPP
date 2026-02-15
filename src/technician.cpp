#include "technician.h"

Technician::Technician(const string &newFirstName, const string &newLastName, const string &newPIN, const string &newResidence, const Date &newHiringDate, const multimap<string, string> &newSpecialties) : Employee(newFirstName, newLastName, newPIN, newResidence, newHiringDate), specialties(newSpecialties) {}

float Technician::getSalary() const
{
	float salary = Employee::getSalary();
	salary += 0.02f * repairRevenue;
	return salary;
}

void Technician::displayDetails(ostream &dev) const
{
	Employee::displayDetails(dev);
	dev << "Role,Technician" << "\n";
	dev << "Active requests," << activeRequests.size() << "\n";
	dev << "Revenue," << repairRevenue << " RON\n";
	dev << "Total Work History," << totalWorkHistory << "\n";
	dev << "Specialties,";
	if (specialties.empty())
		dev << "None";
	else
		for (const auto &entry : specialties)
			dev << entry.first << "->(" << entry.second << ") |";
	dev << "\n";
}

bool Technician::canRepair(const string &applianceType, const string &applianceBrand) const
{
	auto range = specialties.equal_range(applianceType);
	for (auto it = range.first; it != range.second; it++)
		if (it->second == applianceBrand)
			return true;
	return false;
}

void Technician::assignRequest(shared_ptr<Request> req)
{
	if (hasCapacity())
	{
		activeRequests.push_back(req);
		totalWorkHistory += req->getDuration();
	}
}

vector<shared_ptr<Request>> Technician::processTimeStep()
{
	vector<shared_ptr<Request>> finishedReqs;
	for (int i = activeRequests.size() - 1; i >= 0; i--)
	{
		activeRequests[i]->decreaseDuration();
		cout << "   -> " << getFullName() << " processes request "
			 << activeRequests[i]->getID() << " ("
			 << activeRequests[i]->getRemainingDuration() << " remaining)" << endl;
		if (activeRequests[i]->isCompleted())
		{
			finishedReqs.push_back(activeRequests[i]);
			repairRevenue += activeRequests[i]->getPrice();
			activeRequests.erase(activeRequests.begin() + i);
		}
	}
	return finishedReqs;
}

bool Technician::hasCapacity() const
{
	return activeRequests.size() < 3;
}

int Technician::getHistoricalLoad() const
{
	return totalWorkHistory;
}

void Technician::addSpecialty(const string &newType, const string &newBrand)
{
	specialties.insert({newType, newBrand});
}

string Technician::getRole() const
{
	return "Technician";
}