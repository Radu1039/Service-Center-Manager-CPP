#include "receptionist.h"

Receptionist::Receptionist(const string &newFirstName, const string &newLastName, const string &newPIN, const string &newResidence, const Date &newHiringDate, const vector<int> &newIDrequests) : Employee(newFirstName, newLastName, newPIN, newResidence, newHiringDate), requestIDs(newIDrequests) {}

void Receptionist::displayDetails(ostream &dev) const
{
	Employee::displayDetails(dev);
	dev << "Role, Receptionist" << endl;
	dev << "ID Requests, ";
	if (requestIDs.empty())
		dev << "None";
	else
		for (const auto &i : requestIDs)
			dev << i << " ";
	dev << "\n";
}

void Receptionist::addRequest(const int ID)
{
	requestIDs.push_back(ID);
}

int Receptionist::getRequestCount() const
{
	return requestIDs.size();
}

string Receptionist::getRole() const
{
	return "Receptionist";
}