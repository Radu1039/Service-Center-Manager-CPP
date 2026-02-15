#pragma once
#include "service.h"
#include <iostream>
#include <limits>
#include <string>
#define RESET   "\033[0m"
#define RED     "\033[31m"      
#define GREEN   "\033[32m"      
#define YELLOW  "\033[33m"      
#define BLUE    "\033[34m"      
#define CYAN    "\033[36m"      
#define BOLD    "\033[1m"
using namespace std;

class Menu
{
private:
	Service &service;

	void displayMainMenu();
	void clearBuffer();
	void waitForEnter();
	string readString(const string &);
	int readOption();
	int readInt(const string &);
	float readFloat(const string &);
	double readDouble(const string &);

	void employeeMenu();
	void applianceMenu();
	void requestMenu();
	void reportMenu();

	void handleAddEmployee();
	void handleEditEmployee();
	void handleAddAppliance();
	void handleAddRequest();

public:
	Menu(Service &);
	void run();
};