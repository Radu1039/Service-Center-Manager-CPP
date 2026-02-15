#include "person.h"

bool Person::isValidPIN(const string &PINtoCheck) /// https://ro.wikipedia.org/wiki/Cod_numeric_personal_(Rom%C3%A2nia)
{
	if (PINtoCheck.length() != 13)
		return false;

	for (char ch : PINtoCheck)
		if (!isdigit(ch))
			return false;

	int controlDigit = PINtoCheck[12] - '0', calculatedControlDigit = 0;
	const string PINValidationKey = "279146358279";
	for (int i = 0; i < 12; i++)
		calculatedControlDigit += (PINtoCheck[i] - '0') * (PINValidationKey[i] - '0');
	calculatedControlDigit %= 11;
	if (calculatedControlDigit == 10)
		calculatedControlDigit = 1;
	if (calculatedControlDigit == controlDigit)
		return true;
	return false;
}

Person::Person(const string &newFirstName, const string &newLastName, const string &newPIN, const string &newResidence)
{
	setFirstName(newFirstName);
	setLastName(newLastName);
	setPIN(newPIN);
	setResidence(newResidence);
}

int Person::getAge(const Date &currentDate) const
{
	Date birthDate;
	int genderDigit = PIN[0] - '0';
	if (genderDigit == 1 || genderDigit == 2)
		birthDate.year = 1900 + stoi(PIN.substr(1, 2));
	else if (genderDigit == 5 || genderDigit == 6)
		birthDate.year = 2000 + stoi(PIN.substr(1, 2));
	birthDate.month = stoi(PIN.substr(3, 2));
	birthDate.day = stoi(PIN.substr(5, 2));
	int age = currentDate.year - birthDate.year;
	if (currentDate.month < birthDate.month || (currentDate.month == birthDate.month && currentDate.day < birthDate.day))
		age--;
	return age;
}

void Person::setFirstName(const string &newFirstName)
{
	if (newFirstName.length() < 3 || newFirstName.length() > 30)
		throw invalid_argument("First name length must be between 3 and 30 characters");
	firstName = newFirstName;
}

void Person::setLastName(const string &newLastName)
{
	if (newLastName.length() < 3 || newLastName.length() > 30)
		throw invalid_argument("Last name length must be between 3 and 30 characters");
	lastName = newLastName;
}

void Person::setPIN(const string &newPIN)
{
	if (!isValidPIN(newPIN))
		throw invalid_argument("The provided PIN is invalid");
	PIN = newPIN;
}

void Person::setResidence(const string &newResidence)
{
	residence = newResidence;
}

void Person::displayDetails(ostream &dev) const
{
	dev << "First Name Last Name, " << firstName << " " << lastName << "\n";
	dev << "PIN, " << PIN << "\n";
	dev << "Residence, " << residence << "\n";
}

string Person::getPIN() const
{
	return PIN;
}

string Person::getFullName() const
{
	return lastName + " " + firstName;
}

string Person::getResidence() const
{
	return residence;
}