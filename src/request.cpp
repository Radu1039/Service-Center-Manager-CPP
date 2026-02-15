#include "request.h"

int Request::getID() const
{
	return ID;
}

void Request::decreaseDuration()
{
	if (remainingDuration > 0)
		remainingDuration--;
}

Request::Request(const int newID, const string &newBrand, const string &newModel, shared_ptr<Appliance> newAppliance, const string &newTimestamp, const int newComplexity) : ID(newID), brand(newBrand), model(newModel), appliance(newAppliance), timestamp(newTimestamp), complexity(newComplexity)
{
	initialDuration = 0;
	remainingDuration = 0;
	repairPrice = 0.0f;

	if (appliance == nullptr)
		statusMsg = "REJECTED: Appliance type not in catalog";
	else if (complexity == 0)
		statusMsg = "REJECTED: Cannot be repaired";
	else if (complexity < 0 || complexity > 5)
		statusMsg = "REJECTED: Invalid complexity";
	else
	{
		statusMsg = "ACCEPTED";

		Date currentDate;

		int applianceAge = currentDate.year - appliance->getFabricationYear();
		if (applianceAge < 1)
			applianceAge = 1;
		initialDuration = applianceAge * complexity;
		remainingDuration = initialDuration;
		repairPrice = appliance->getPrice() * this->initialDuration;
	}
}

bool Request::isCompleted() const
{
	return remainingDuration <= 0;
}

float Request::getPrice() const
{
	return repairPrice;
}

int Request::getDuration() const
{
	return initialDuration;
}

shared_ptr<Appliance> Request::getAppliance() const
{
	return appliance;
}

string Request::getStatus() const
{
	return statusMsg;
}

string Request::getTimestamp() const
{
	return timestamp;
}

string Request::getBrandModel() const
{
	return brand + " " + model;
}

void Request::displayRequest() const
{
	cout << "ID: " << ID << " | " << getBrandModel() << " | Pret: " << repairPrice << " RON | Durata: " << initialDuration << endl;
}

int Request::getRemainingDuration() const
{
	return remainingDuration;
}

void Request::setAssignedTechnician(shared_ptr<Technician> tech)
{
	assignedTechnician = tech;
}

shared_ptr<Technician> Request::getAssignedTechnician() const
{
	return assignedTechnician;
}

void Request::setStatus(const string &s)
{
	statusMsg = s;
}