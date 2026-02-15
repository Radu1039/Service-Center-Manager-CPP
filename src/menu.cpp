#include "menu.h"
#include "receptionist.h"
#include "technician.h"
#include "supervisor.h"
#include "fridge.h"
#include "tv.h"
#include "washingmachine.h"

Menu::Menu(Service &ser) : service(ser) {}

void Menu::clearBuffer()
{
	cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

void Menu::waitForEnter()
{
	cout << "\n[Press ENTER to continue...]";
	cin.ignore(numeric_limits<streamsize>::max(), '\n');
	cin.get();
}

int Menu::readOption()
{
	int option;
	cout << ">> Your option: ";
	if (!(cin >> option))
	{
		cin.clear();
		clearBuffer();
		return -1;
	}
	return option;
}

string Menu::readString(const string &s)
{
	string value;
	cout << s;
	if (cin >> value)
	{
		clearBuffer();
		return value;
	}
	else
	{
		cin.clear();
		clearBuffer();
		return "";
	}
}

int Menu::readInt(const string &i)
{
	int value;
	while (true)
	{
		cout << i;
		if (cin >> value)
		{
			clearBuffer();
			return value;
		}
		else
		{
			cout << RED << "[Input Error] Invalid format. Please enter an integer number." << RESET << "\n";
			cin.clear();
			clearBuffer();
		}
	}
}

float Menu::readFloat(const string &f)
{
	float value;
	while (true)
	{
		cout << f;
		if (cin >> value)
		{
			clearBuffer();
			return value;
		}
		else
		{
			cout << RED << "[Input Error] Invalid format. Please enter a decimal number (float)." << RESET << "\n";
			cin.clear();
			clearBuffer();
		}
	}
}

double Menu::readDouble(const string &d)
{
	double value;
	while (true)
	{
		cout << d;
		if (cin >> value)
		{
			clearBuffer();
			return value;
		}
		else
		{
			cout << RED << "[Input Error] Invalid format. Please enter a decimal number (double)." << RESET << "\n";
			cin.clear();
			clearBuffer();
		}
	}
}

void Menu::run()
{
	bool running = true;
	while (running)
	{
		displayMainMenu();
		int option = readOption();

		try
		{
			switch (option)
			{
			case 1:
				employeeMenu();
				break;
			case 2:
				applianceMenu();
				break;
			case 3:
				requestMenu();
				break;
			case 4:
				reportMenu();
				break;
			case 0:
				running = false;
				cout << GREEN << "Goodbye!" << RESET << endl;
				break;
			default:
				cout << RED << "[Error]: Invalid option! Try again" << RESET << endl;
			}
		}
		catch (const exception &e)
		{
			cout << '\n'
				 << RED << BOLD << "[CRITICAL ERROR]: Operation has failed." << RESET;
			cout << '\n'
				 << RED << "Reason: " << e.what() << RESET << endl;
		}
		if (running && option == -1)
		{
		}
	}
}

void Menu::displayMainMenu()
{
	cout << '\n'
		 << BLUE << "==========================================" << RESET << endl;
	cout << BLUE << BOLD << "          SERVICE CENTER MANAGER          " << RESET << endl;
	cout << BLUE << "==========================================" << RESET << endl;
	cout << "1. Employee Management" << endl;
	cout << "2. Appliance Management" << endl;
	cout << "3. Request Processing & Simulation" << endl;
	cout << "4. Reports" << endl;
	cout << "0. Exit" << endl;
	cout << BLUE << "==========================================" << RESET << endl;
}

void Menu::employeeMenu()
{
	bool back = false;
	while (!back)
	{
		cout << "\n"
			 << CYAN << "--- EMPLOYEE MANAGEMENT ---" << RESET << endl;
		cout << "1. Display all employees" << endl;
		cout << "2. Load employees from CSV file" << endl;
		cout << "3. Manually add employee" << endl;
		cout << "4. Remove employee" << endl;
		cout << "5. Edit employee" << endl;
		cout << "6. Search by PIN" << endl;
		cout << "0. Back to Main Menu" << endl;

		int opt = readOption();
		try
		{
			switch (opt)
			{
			case 1:
				cout << endl;
				service.displayEmployeeList();
				waitForEnter();
				break;
			case 2:
			{
				string filename = readString("File name (Type '.' for default: tests/employees.csv): ");
				cout << endl;
				if (filename == ".")
					service.loadEmployeesFromFile("tests/employees.csv");
				else
					service.loadEmployeesFromFile("tests/" + filename);
				waitForEnter();
			}
			break;
			case 3:
				handleAddEmployee();
				waitForEnter();
				break;
			case 4:
			{
				int id = readInt("ID of employee to remove: ");
				service.removeEmployee(id);
				waitForEnter();
			}
			break;
			case 5:
				handleEditEmployee();
				waitForEnter();
				break;
			case 6:
			{
				string cnp = readString("Enter PIN: ");
				service.displayByPIN(cnp);
				waitForEnter();
			}
			break;
			case 0:
				back = true;
				break;
			default:
				cout << RED << "Invalid option" << RESET << endl;
			}
		}
		catch (const exception &e)
		{
			cout << "\n"
				 << RED << "[Error Employee Operation]: " << e.what() << RESET << endl;
			waitForEnter();
		}
	}
}

void Menu::handleAddEmployee()
{
	cout << "\n"
		 << CYAN << "[Manual Addition]" << RESET << endl;
	int type = readInt("Type (1-Receptionist, 2-Technician, 3-Supervisor): ");

	string fn = readString("Last Name: ");
	string ln = readString("First Name: ");
	string cnp = readString("PIN: ");
	string city = readString("Residence: ");

	cout << "Hiring date:" << endl;
	int d = readInt("  Day: ");
	int m = readInt("  Month: ");
	int y = readInt("  Year: ");
	Date hDate = {d, m, y};

	string typeStr;
	string specificData = "";
	switch (type)
	{
	case 1:
	{
		typeStr = "Receptionist";
		break;
	}
	case 2:
	{
		typeStr = "Technician";
		cout << "\n--- Adding Specialties ---" << endl;
		cout << "(Write 'stop' or '0' at Type to finish)" << endl;

		while (true)
		{
			string specType, specBrand;
			specType = readString(">> Appliance Type (ex: Fridge, TV): ");

			if (specType == "stop")
				break;

			specBrand = readString(">> Brand (ex: Arctic, Sony): ");

			if (!specificData.empty())
			{
				specificData += "|";
			}
			specificData += specType + ";" + specBrand;
		}
		break;
	}
	case 3:
	{
		typeStr = "Supervisor";
		break;
	}
	default:
	{
		cout << RED << "[Error] Unknown employee type." << RESET << endl;
		return;
	}
	}

	try
	{
		shared_ptr<Employee> emp = EmployeeFactory::createEmployee(
			typeStr, fn, ln, cnp, city, hDate, specificData);

		service.addEmployee(emp);
		cout << GREEN << ">> Employee added successfully" << RESET << endl;
	}
	catch (const exception &e)
	{
		cout << RED << "[Error] Could not create employee: " << e.what() << RESET << endl;
	}
}

void Menu::handleEditEmployee()
{
	int id = readInt("ID of employee to edit: ");

	cout << YELLOW << "Type '-' to keep current values." << RESET << endl;

	string fn, ln, city, type, brand;

	fn = readString("New Last name: ");
	if (fn == "-")
		fn = "";

	ln = readString("New First name: ");
	if (ln == "-")
		ln = "";

	city = readString("New residence: ");
	if (city == "-")
		city = "";

	type = readString("(Technicians only) Add new specialty (or '-' to skip): ");

	if (type != "-" && !type.empty())
	{
		brand = readString("Brand: ");
	}
	else
	{
		type = "";
		brand = "";
	}

	service.editEmployee(id, fn, ln, city, type, brand);
	cout << GREEN << ">> Edit operation processed." << RESET << endl;
}

void Menu::applianceMenu()
{
	bool back = false;
	while (!back)
	{
		cout << "\n"
			 << CYAN << "--- APPLIANCE MANAGEMENT ---" << RESET << endl;
		cout << "1. Add appliance to catalog" << endl;
		cout << "2. Remove appliance from catalog" << endl;
		cout << "0. Back" << endl;

		int opt = readOption();
		try
		{
			switch (opt)
			{
			case 1:
				handleAddAppliance();
				waitForEnter();
				break;
			case 2:
			{
				string brand = readString("Brand: ");
				string model = readString("Model: ");
				auto dummy = make_shared<Fridge>(brand, model, 2000, 0, false);
				service.removeCatalogItem(dummy);
				waitForEnter();
			}
			break;
			case 0:
				back = true;
				break;
			default:
				cout << RED << "Invalid option." << RESET << endl;
			}
		}
		catch (const exception &e)
		{
			cout << "\n"
				 << RED << "[Appliance Management Error]: " << e.what() << RESET << endl;
			waitForEnter();
		}
	}
}

void Menu::handleAddAppliance()
{
	int type = readInt("Type (1-Fridge, 2-TV, 3-WashingMachine): ");

	string brand = readString("Brand: ");
	string model = readString("Model: ");

	int year = readInt("Fabrication year: ");
	float price = readFloat("Catalog Price: ");

	string typeStr;
	string specificData;
	switch (type)
	{
	case 1:
	{
		typeStr = "Fridge";
		int fr = readInt("Has freezer? (1-Yes, 0-No): ");

		specificData = to_string(fr);
		break;
	}
	case 2:
	{
		typeStr = "TV";
		double diag = readDouble("Diagonal: ");
		string unit = readString("Unit (inch/cm): ");

		specificData = to_string(diag) + ";" + unit;
		break;
	}
	case 3:
	{
		typeStr = "WashingMachine";
		double cap = readDouble("Capacity (kg): ");

		specificData = to_string(cap);
		break;
	}
	default:
	{
		cout << RED << "[Error] Invalid appliance type selected." << RESET << endl;
		return;
	}
	}

	try
	{
		shared_ptr<Appliance> app = ApplianceFactory::createAppliance(
			typeStr, brand, model, year, price, specificData);

		service.addCatalogItem(app);
	}
	catch (const exception &e)
	{
		cout << RED << "[Error] Could not create appliance: " << e.what() << RESET << endl;
	}
}

void Menu::requestMenu()
{
	bool back = false;
	while (!back)
	{
		cout << "\n"
			 << CYAN << "--- REQUEST PROCESSING & SIMULATION ---" << RESET << endl;
		cout << "1. Load requests from CSV file" << endl;
		cout << "2. Manually add request" << endl;
		cout << "3. SIMULATION: Forward 1 hour" << endl;
		cout << "4. SIMULARE: Fast Forward (5 hours)" << endl;
		cout << "5. Display finished requests" << endl;
		cout << "6. Display rejected requests" << endl;
		cout << "0. Back" << endl;

		int opt = readOption();
		try
		{
			switch (opt)
			{
			case 1:
			{
				string filename = readString("File name (Type '.' for default: tests/requests.csv): ");
				if (filename == ".")
					service.loadRequestFromFile("tests/requests.csv");
				else
					service.loadRequestFromFile("tests/" + filename);
				waitForEnter();
			}
			break;
			case 2:
				handleAddRequest();
				waitForEnter();
				break;
			case 3:
				service.runSimulationStep();
				waitForEnter();
				break;
			case 4:
				for (int i = 0; i < 5; i++)
					service.runSimulationStep();
				cout << "\n"
					 << GREEN << "[Info] Rapid simulation finished" << RESET << endl;
				waitForEnter();
				break;
			case 5:
				service.displayCompletedRequests();
				waitForEnter();
				break;
			case 6:
				service.displayFailedRepairs();
				waitForEnter();
				break;
			case 0:
				back = true;
				break;
			default:
				cout << RED << "Invalid option." << RESET << endl;
			}
		}
		catch (const exception &e)
		{
			cout << "\n"
				 << RED << "[Simulation Error]: " << e.what() << RESET << endl;
			waitForEnter();
		}
	}
}

void Menu::handleAddRequest()
{
	int id = readInt("Request ID: ");
	int complexity = readInt("Complexity: ");

	cout << "\n"
		 << CYAN << "--- Appliance Details ---" << RESET << endl;
	int typeIndex = readInt("Tip (1-Fridge, 2-TV, 3-WashingMachine): ");
	string brand = readString("Brand: ");
	string model = readString("Model: ");

	int year = readInt("Year: ");
	float price = readFloat("Price: ");

	string typeStr;
	string specificData;
	switch (typeIndex)
	{
	case 1:
	{
		typeStr = "Fridge";
		int hasFreezer = readInt("Has freezer? (1-Yes, 0-No): ");

		specificData = to_string(hasFreezer);
		break;
	}
	case 2:
	{
		typeStr = "TV";
		double diag = readDouble("Diagonal: ");
		string unit = readString("Unit (ex: inch, cm): ");

		specificData = to_string(diag) + ";" + unit;
		break;
	}
	case 3:
	{
		typeStr = "WashingMachine";
		double capacity = readDouble("Capacity (kg):");

		specificData = to_string(capacity);
		break;
	}
	default:
	{
		cout << YELLOW << "[Warning] Invalid type. Creating generic fridge" << RESET << endl;
		typeStr = "Fridge";
		specificData = "0";
		break;
	}
	}

	try
	{
		shared_ptr<Appliance> app = ApplianceFactory::createAppliance(
			typeStr, brand, model, year, price, specificData);

		auto req = make_shared<Request>(id, brand, model, app, "MANUAL-ENTRY", complexity);
		service.addRequest(req);
		cout << GREEN << ">> Request added successfully" << RESET << endl;
	}
	catch (const exception &e)
	{
		cout << RED << "[Error] Could not create request: " << e.what() << RESET << endl;
	}
}

void Menu::reportMenu()
{
	bool back = false;
	while (!back)
	{
		cout << "\n"
			 << CYAN << "--- REPORTS (Supervisor) ---" << RESET << endl;
		cout << "1. Report: Top Salaries (CSV)" << endl;
		cout << "2. Report: Longest Repair (CSV)" << endl;
		cout << "3. Raport: Pending Requests (CSV)" << endl;
		cout << "0. Back" << endl;

		int opt = readOption();
		try
		{
			switch (opt)
			{
			case 1:
				service.reportTopSalaries();
				waitForEnter();
				break;
			case 2:
				service.reportLongestRepair();
				waitForEnter();
				break;
			case 3:
				service.reportPendingRequests();
				waitForEnter();
				break;
			case 0:
				back = true;
				break;
			default:
				cout << RED << "Invalid option." << RESET << endl;
			}
		}
		catch (const exception &e)
		{
			cout << "\n"
				 << RED << "[Report Error]: " << e.what() << RESET << endl;
			cout << YELLOW << "Note: Reports require a supervisor in the service" << RESET << endl;
			waitForEnter();
		}
	}
}