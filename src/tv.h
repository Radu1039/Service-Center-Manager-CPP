#pragma once
#include "appliance.h"

class TV : public Appliance
{
private:
	double diagonal;
	string unit;

public:
	TV(const string &, const string &, const int, const float, const double, const string &);
	void displayDetails(ostream &) const override;
	string getType() const override;
};