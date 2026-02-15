#pragma once
#include <string>
#include <memory>
#include <iostream>
#include "date.h"
#include "appliance.h"
using namespace std;

class Technician;

class Request
{
private:
	const int ID;
	string brand, model;
	shared_ptr<Appliance> appliance;
	string timestamp;
	int complexity, initialDuration, remainingDuration;
	float repairPrice;
	string statusMsg;
	shared_ptr<Technician> assignedTechnician;

public:
	Request(const int, const string &, const string &, shared_ptr<Appliance>, const string &, const int);
	int getID() const;
	void decreaseDuration();
	bool isCompleted() const;
	float getPrice() const;
	int getDuration() const;
	shared_ptr<Appliance> getAppliance() const;
	string getStatus() const;
	string getTimestamp() const;
	string getBrandModel() const;
	void displayRequest() const;
	int getRemainingDuration() const;
	void setAssignedTechnician(shared_ptr<Technician>);
	shared_ptr<Technician> getAssignedTechnician() const;
	void setStatus(const string &);
};