#include "employeefactory.h"

multimap<string, string> EmployeeFactory::parseSpecialties(const string &rawSpecs)
{
	multimap<string, string> specs;
	if (rawSpecs.empty() || rawSpecs == "-")
		return specs;

	stringstream ss(rawSpecs);
	string segment;
	while (getline(ss, segment, '|'))
	{
		size_t delim = segment.find(';');
		if (delim != string::npos)
		{
			string type = segment.substr(0, delim);
			string brand = segment.substr(delim + 1);
			specs.insert({type, brand});
		}
	}
	return specs;
}

shared_ptr<Employee> EmployeeFactory::createEmployee(const string &type, const string &firstName, const string &lastName, const string &cnp, const string &city, const Date &hiringDate, const string &specificData)
{
	if (type == "Receptionist")
	{
		return make_shared<Receptionist>(firstName, lastName, cnp, city, hiringDate);
	}
	else if (type == "Supervisor")
	{
		return make_shared<Supervisor>(firstName, lastName, cnp, city, hiringDate);
	}
	else if (type == "Technician")
	{
		auto specs = parseSpecialties(specificData);
		return make_shared<Technician>(firstName, lastName, cnp, city, hiringDate, specs);
	}

	throw runtime_error("Unknown employee type: " + type);
}