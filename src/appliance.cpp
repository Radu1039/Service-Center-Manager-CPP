#include "appliance.h"
#include <stdexcept>

void Appliance::displayDetails(ostream &dev) const
{
	dev << "Brand: " << brand << endl;
	dev << "Model: " << model << endl;
	dev << "Fabrication Year: " << fabricationYear << endl;
	dev << "Catalog Price: " << catalogPrice << endl;
}

string Appliance::getBrand() const
{
	return brand;
}

string Appliance::getModel() const
{
	return model;
}

int Appliance::getFabricationYear() const
{
	return fabricationYear;
}

float Appliance::getPrice() const
{
	return catalogPrice;
}

Appliance::Appliance(const string &newBrand, const string &newModel, const int newFabricationYear, const float newCatalogPrice) : brand(newBrand), model(newModel), fabricationYear(newFabricationYear), catalogPrice(newCatalogPrice)
{
	if (newCatalogPrice < 0)
		throw invalid_argument("Price cannot be negative");
	if (newFabricationYear < 1900)
		throw invalid_argument("Appliance too old");
}