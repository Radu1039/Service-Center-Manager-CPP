#include "washingmachine.h"

void WashingMachine::displayDetails(ostream &dev) const
{
	Appliance::displayDetails(dev);
	dev << endl;
	dev << "Washing Machine: " << endl;
	dev << "Has a capacity of " << capacityKg << " kg" << endl;
}

WashingMachine::WashingMachine(const string &newBrand, const string &newModel, const int newFabricationYear, const float newCatalogPrice, const double newCapacityKg) : Appliance(newBrand, newModel, newFabricationYear, newCatalogPrice), capacityKg(newCapacityKg)
{
	if (newCapacityKg <= 0)
		throw invalid_argument("Capacity must be positive");
}

string WashingMachine::getType() const
{
	return "WashingMachine";
}