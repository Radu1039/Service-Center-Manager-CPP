#pragma once
#include "person.h"
#include <vector>
#include <memory>

class Employee : public Person
{
protected:
	static int totalEmployeeCount;
	const int ID;
	Date hiringDate;
	int baseSalary = 4000;

public:
	virtual float getSalary() const;
	int getSeniority() const;
	Employee(const string &, const string &, const string &, const string &, const Date &);
	virtual ~Employee() = default;
	int getID() const;
	void displayDetails(ostream &) const override;
	virtual string getRole() const = 0;
};