#include "tv.h"

void TV::displayDetails(ostream &dev) const
{

	Appliance::displayDetails(dev);
	dev << endl;
	dev << "TV: " << endl;
	dev << "The diagonal is " << diagonal << " " << unit << endl;
}

TV::TV(const string &newBrand, const string &newModel, const int newFabricationYear, const float newCatalogPrice, const double newDiagonal, const string &newUnit) : Appliance(newBrand, newModel, newFabricationYear, newCatalogPrice), diagonal(newDiagonal), unit(newUnit)
{
	if (newDiagonal <= 0)
		throw invalid_argument("TV diagonal must be positive");
}

string TV::getType() const
{
	return "TV";
}