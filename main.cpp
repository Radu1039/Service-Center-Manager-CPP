#include <iostream>
#include "service.h"
#include "menu.h"

using namespace std;

int main()
{
	Service &service = Service::getInstance();
	Menu menu(service);
	menu.run();
	return 0;
}