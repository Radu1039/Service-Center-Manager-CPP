#pragma once
#include <ctime>
#include <iostream>
using namespace std;

struct Date
{
    int day, month, year;

    Date();
    Date(int, int, int);
    friend ostream& operator<<(ostream &, const Date &);
};