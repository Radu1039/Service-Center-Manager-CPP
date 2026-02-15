#include "appliancefactory.h"

shared_ptr<Appliance> ApplianceFactory::createAppliance(const string &type, const string &brand, const string &model, int year, float price, const string &specificData)
{
	if (type == "Fridge")
	{
		bool hasFreezer = (stoi(specificData) == 1);
		return make_shared<Fridge>(brand, model, year, price, hasFreezer);
	}
	else if (type == "TV")
	{
		size_t delimPos = specificData.find(';');
		double diag = stod(specificData.substr(0, delimPos));
		string unit = specificData.substr(delimPos + 1);
		return make_shared<TV>(brand, model, year, price, diag, unit);
	}
	else if (type == "WashingMachine")
	{
		double capacity = stod(specificData);
		return make_shared<WashingMachine>(brand, model, year, price, capacity);
	}

	throw runtime_error("Unknown appliance type: " + type);
}
