#pragma once
#include "appliance.h"
#include "fridge.h"
#include "tv.h"
#include "washingmachine.h"
#include <memory>
#include <string>
#include <vector>

class ApplianceFactory /// Simple Factory: https://refactoring.guru/design-patterns/factory-comparison
{
public:
	static shared_ptr<Appliance> createAppliance(const string &, const string &, const string &, int, float, const string &);
};