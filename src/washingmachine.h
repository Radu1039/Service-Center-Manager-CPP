#pragma once
#include "appliance.h"

class WashingMachine : public Appliance
{
private:
	double capacityKg;

public:
	WashingMachine(const string &, const string &, const int, const float, const double);
	void displayDetails(ostream &) const override;
	string getType() const override;
};