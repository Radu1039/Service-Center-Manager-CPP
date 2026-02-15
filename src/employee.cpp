#include "employee.h"

int Employee::totalEmployeeCount = 0;

int Employee::getSeniority() const
{
	Date currentDate;

	int seniority = currentDate.year - hiringDate.year;
	if (currentDate.month < hiringDate.month || (currentDate.month == hiringDate.month && currentDate.day < hiringDate.day))
		seniority--;
	return seniority;
}

Employee::Employee(const string &newFirstName, const string &newLastName, const string &newPIN, const string &newResidence, const Date &newHiringDate) : Person(newFirstName, newLastName, newPIN, newResidence), ID(++totalEmployeeCount), hiringDate(newHiringDate)
{
	Date currentTime;
	if (getAge(currentTime) < 16)
		throw invalid_argument("Employee must have at least 16 yo");
}

float Employee::getSalary() const
{
	float salary = (float)baseSalary;
	salary += 0.05f * baseSalary * (getSeniority() / 3);
	if (residence != "Bucuresti")
		salary += 400.0f;
	return salary;
}

int Employee::getID() const
{
	return ID;
}

void Employee::displayDetails(ostream &dev) const
{
	Person::displayDetails(dev);
	dev << "ID," << ID << "\n";
	dev << "Hiring date," << hiringDate << "\n";
	dev << "Salary," << getSalary() << "\n";
}