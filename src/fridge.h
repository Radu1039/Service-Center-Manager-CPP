#pragma once
#include "appliance.h"

class Fridge : public Appliance
{
	bool hasFreezer;

public:
	Fridge(const string &, const string &, const int, const float, const bool);
	void displayDetails(ostream &) const override;
	string getType() const override;
};