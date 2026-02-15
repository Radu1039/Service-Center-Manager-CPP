#include "date.h"
#define _CRT_SECURE_NO_WARNINGS

Date::Date()
{
	time_t currentTime = time(0);
	tm *localTime = localtime(&currentTime);

	year = 1900 + localTime->tm_year;
	month = 1 + localTime->tm_mon;
	day = localTime->tm_mday;
}

Date::Date(const int d, const int m, const int y) : day(d), month(m), year(y) {}

ostream &operator<<(ostream &dev, const Date &d)
{
	if (d.day < 10)
		dev << "0";
	dev << d.day << "/";

	if (d.month < 10)
		dev << "0";
	dev << d.month << "/" << d.year;
	return dev;
}