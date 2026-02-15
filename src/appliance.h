#pragma once
#include <iostream>
#include <string>
using namespace std;

class Appliance
{
protected:
	string brand, model;
	int fabricationYear;
	float catalogPrice;

public:
	virtual string getType() const = 0;
	Appliance(const string &, const string &, const int, const float);
	virtual ~Appliance() {};
	virtual void displayDetails(ostream &) const;
	string getBrand() const;
	string getModel() const;
	int getFabricationYear() const;
	float getPrice() const;
};