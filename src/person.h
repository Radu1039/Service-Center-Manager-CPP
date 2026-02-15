#pragma once
#include <iostream>
#include <string>
#include <cstring>
#include <stdexcept>
#include <cctype>
#include "date.h"
using namespace std;

class Person
{
protected:
	string firstName, lastName, PIN, residence;
	static bool isValidPIN(const string &);

public:
	virtual ~Person() {};
	Person() {};
	Person(const string &, const string &, const string &, const string &);
	int getAge(const Date &) const;
	void setFirstName(const string &);
	void setLastName(const string &);
	void setPIN(const string &);
	void setResidence(const string &);
	string getPIN() const;
	virtual void displayDetails(ostream &) const;
	string getFullName() const;
	string getResidence() const;
};
