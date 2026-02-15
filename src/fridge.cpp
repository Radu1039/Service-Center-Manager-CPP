#include "fridge.h"

void Fridge::displayDetails(ostream &dev) const
{
	Appliance::displayDetails(dev);
	dev << "Fridge: " << endl;
	dev << "Has freezer? : ";
	if (hasFreezer)
		dev << "Yes";
	else
		dev << "No";
	dev << endl;
}

Fridge::Fridge(const string &newBrand, const string &newModel, const int newFabricationYear, const float newCatalogPrice, const bool newHasFreezer) : Appliance(newBrand, newModel, newFabricationYear, newCatalogPrice), hasFreezer(newHasFreezer) {}

string Fridge::getType() const
{
	return "Fridge";
}