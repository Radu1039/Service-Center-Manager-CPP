#include "service.h"

vector<string> splitCSVLine(const string &line)
{
	vector<string> items;
	stringstream ss(line);
	string item;
	while (getline(ss, item, ','))
		items.push_back(item);
	return items;
}

void Service::addEmployee(shared_ptr<Employee> newEmployee)
{
	employees.push_back(move(newEmployee));
	cout << "Employee succesfully added" << endl;
}

void Service::removeEmployee(const int ID)
{
	for (auto it = employees.begin(); it != employees.end(); it++)
		if ((*it)->getID() == ID)
		{
			employees.erase(it);
			cout << "Employee succesfully removed" << endl;
			return;
		}
	cout << "Employee with the ID " << ID << " was not found" << endl;
}

void Service::editEmployee(const int ID, const string &newFirstName, const string &newLastName, const string &newResidence, const string &newType, const string &newBrand)
{
	bool found = 0;
	for (auto &a : employees)
		if (a->getID() == ID)
		{
			found = 1;
			if (!newFirstName.empty())
			{
				a->setFirstName(newFirstName);
				cout << "First name updated/edited" << endl;
			}
			if (!newLastName.empty())
			{
				a->setLastName(newLastName);
				cout << "Last name updated/edited" << endl;
			}
			if (!newResidence.empty())
			{
				a->setResidence(newResidence);
				cout << "Residence updated/edited" << endl;
			}
			if (!newType.empty() && !newBrand.empty())
			{
				Technician *t = dynamic_cast<Technician *>(a.get());
				if (t != nullptr)
				{
					t->addSpecialty(newType, newBrand);
					cout << "New type and brand added" << endl;
				}
				else
					cout << "Cant be added to non technician employee" << endl;
			}
			cout << endl;
			break;
		}
	if (!found)
		cout << "Employee with the ID " << ID << " was not found" << endl;
}

void Service::functionalService() const
{
	int receptionistCount = 0, technicianCount = 0, supervisorCount = 0;
	for (const auto &a : employees)
	{
		if (dynamic_cast<Receptionist *>(a.get()) != nullptr)
			receptionistCount++;
		if (dynamic_cast<Technician *>(a.get()) != nullptr)
			technicianCount++;
		if (dynamic_cast<Supervisor *>(a.get()) != nullptr)
			supervisorCount++;
	}
	string errMsg = "";
	bool functional = 1;
	if (receptionistCount < 1)
	{
		errMsg += "Not enough receptionist. Receptionist count: " + to_string(receptionistCount) + " | Required: 1.\n";
		functional = 0;
	}
	if (technicianCount < 3)
	{
		errMsg += "Not enough technicians. Technician count: " + to_string(technicianCount) + " | Required: 3.\n";
		functional = 0;
	}
	if (supervisorCount < 1)
	{
		errMsg += "Not enough supervisors. Supervisor count: " + to_string(supervisorCount) + " | Required: 1.\n";
		functional = 0;
	}

	if (functional == 0)
		throw runtime_error("Service not functional\n" + errMsg);
}

void Service::displayByPIN(const string &newPIN) const
{
	bool found = false;
	for (auto &a : employees)
		if (a->getPIN() == newPIN)
		{
			found = true;
			a->displayDetails(cout);
			break;
		}
	if (!found)
		cout << "Employee with given PIN " << newPIN << " has not been found";
}

void Service::displayEmployeeList() const
{
	if (employees.empty())
		cout << "None";
	else
		for (auto &a : employees)
		{
			a->displayDetails(cout);
			cout << endl;
		}
}

void Service::addCatalogItem(shared_ptr<Appliance> newCatalogItem)
{
	for (const auto &a : catalog)
	{
		if (a->getBrand() == newCatalogItem->getBrand() && a->getModel() == newCatalogItem->getModel())
		{
			cout << "Catalog item already added";
			return;
		}
	}
	catalog.push_back(newCatalogItem);
	cout << ">>New catalog item added: " << newCatalogItem->getBrand() << " " << newCatalogItem->getModel();
}

void Service::removeCatalogItem(shared_ptr<Appliance> catalogItemToRemove)
{
	for (auto it = catalog.begin(); it != catalog.end(); it++)
	{
		if ((*it)->getBrand() == catalogItemToRemove->getBrand() && (*it)->getModel() == catalogItemToRemove->getModel())
		{
			catalog.erase(it);
			cout << "Catalog item succesfully removed";
			return;
		}
	}
	cout << "Catalog item has not been found" << endl;
}

void Service::displayCompletedRequests() const
{
	float totalSum = 0;
	for (const auto &req : completedRequests)
	{
		req->displayRequest();
		totalSum += req->getPrice();
	}
	cout << "TOTAL REVENUE: " << totalSum << " RON" << endl;
}

void Service::addRequest(shared_ptr<Request> req)
{
	if (req->getStatus() == "ACCEPTED")
	{
		pendingRequests.push_back(req);
		cout << "Request " << req->getID() << " placed on waiting list" << endl;
		sort(pendingRequests.begin(), pendingRequests.end(), [](const shared_ptr<Request> &a, const shared_ptr<Request> &b)
			 { return a->getTimestamp() < b->getTimestamp(); });
	}
	else if (req->getStatus().find("REJECTED") != string::npos)
	{
		rejectedRequests.push_back(req);
		cout << "Request " << req->getID() << " has been " << req->getStatus() << endl;
	}

	Receptionist *bestRec = nullptr;
	int minRequests = 99999999;
	for (auto &emp : employees)
	{
		Receptionist *rec = dynamic_cast<Receptionist *>(emp.get());
		if (rec != nullptr && rec->getRequestCount() < minRequests)
		{
			minRequests = rec->getRequestCount();
			bestRec = rec;
		}
	}

	if (bestRec != nullptr)
	{
		bestRec->addRequest(req->getID());
		cout << "\nRegistered by " << bestRec->getFullName() << " who had " << minRequests << " requests" << endl;
	}
}

void Service::assignPendingRequests()
{
	for (auto it = pendingRequests.begin(); it != pendingRequests.end();)
	{
		shared_ptr<Technician> bestTech = nullptr;
		int minLoad = 99999999;
		string type = (*it)->getAppliance()->getType();
		string brand = (*it)->getAppliance()->getBrand();
		bool competenceExists = 0;
		for (auto &emp : employees)
		{
			shared_ptr<Technician> tech = dynamic_pointer_cast<Technician>(emp);
			if (tech != nullptr)
			{
				if (tech->canRepair(type, brand))
				{
					competenceExists = 1;
					if (tech->hasCapacity() && tech->getHistoricalLoad() < minLoad)
					{
						minLoad = tech->getHistoricalLoad();
						bestTech = tech;
					}
				}
			}
		}
		if (bestTech != nullptr)
		{
			bestTech->assignRequest(*it);
			(*it)->setAssignedTechnician(bestTech);
			cout << "Request " << (*it)->getID() << " allocated to " << bestTech->getFullName() << endl;
			it = pendingRequests.erase(it);
		}
		else if (!competenceExists)
		{

			cout << "[AUTO-REJECT] Request " << (*it)->getID() << " rejected. No technician with skill for " << brand << " " << type << endl;

			(*it)->setStatus("REJECTED: No technician available for this brand/type");
			rejectedRequests.push_back(*it);

			it = pendingRequests.erase(it);
		}
		else
			it++;
	}
}

void Service::runSimulationStep()
{
	currentTime++;
	cout << "\n[Time " << currentTime << "]" << endl;
	assignPendingRequests();

	for (auto &emp : employees)
	{
		Technician *tech = dynamic_cast<Technician *>(emp.get());
		if (tech != nullptr)
		{
			vector<shared_ptr<Request>> finished = tech->processTimeStep();
			if (!finished.empty())
				for (auto &req : finished)
				{
					completedRequests.push_back(req);
					cout << "[FINISHED] Request " << req->getID() << " (" << req->getBrandModel() << ") repaired by " << tech->getFullName() << endl;
				}
		}
	}

	cout << "Pending requests: ";
	if (pendingRequests.empty())
		cout << "None";
	else
		for (const auto &req : pendingRequests)
			cout << req->getID() << ", ";
	cout << endl;
}

void Service::displayFailedRepairs() const
{
	map<string, int> counts;
	for (const auto &req : rejectedRequests)
		counts[req->getBrandModel()]++;
	if (counts.empty())
	{
		cout << "No failed repairs recorded" << endl;
		return;
	}
	vector<pair<string, int>> sortedVector;
	for (const auto &entry : counts)
		sortedVector.push_back(entry);
	sort(sortedVector.begin(), sortedVector.end(), [](const pair<string, int> &a, const pair<string, int> &b)
		 { return a.second > b.second; });

	for (const auto &a : sortedVector)
		cout << a.first << " - " << a.second << " rejected requests" << endl;
}

Supervisor *Service::getBestSupervisor() const
{
	Supervisor *bestSup = nullptr;
	int minLoad = 99999999;
	for (const auto &emp : employees)
	{
		Supervisor *sup = dynamic_cast<Supervisor *>(emp.get());
		if (sup != nullptr && sup->getReportCount() < minLoad)
		{
			minLoad = sup->getReportCount();
			bestSup = sup;
		}
	}
	return bestSup;
}

void Service::reportTopSalaries() const
{
	Supervisor *boss = getBestSupervisor();
	if (boss)
		boss->generateTopSalaries(employees);
	else
		cout << "Error: No supervisors present" << endl;
}

void Service::reportLongestRepair() const
{
	Supervisor *boss = getBestSupervisor();
	if (boss)
		boss->generateLongestRepairTech(completedRequests);
	else
		cout << "Error: No supervisors present" << endl;
}

void Service::reportPendingRequests() const
{
	Supervisor *boss = getBestSupervisor();
	if (boss)
		boss->generateSortedPendingRequests(pendingRequests);
	else
		cout << "Error: No supervisors present" << endl;
}

void Service::loadEmployeesFromFile(const string &filename)
{
	ifstream f(filename);
	if (!f.is_open())
	{
		cerr << "CRITICAL ERROR: Couldnt open file: " << filename << endl;
		return;
	}
	string line;
	int lineCount = 0, successCount = 0;
	cout << "\n=== LOADING EMPLOYEES FROM " << filename << " ===" << endl;
	while (getline(f, line))
	{
		lineCount++;
		if (line.empty())
			continue;
		try
		{
			vector<string> data = splitCSVLine(line);

			if (data.size() < 8)
				throw runtime_error("Insufficent data on line");

			string type = data[0], firstName = data[1], lastName = data[2], pin = data[3], city = data[4], specificData;

			if (pin.length() != 13)
				throw runtime_error("Invalid PIN (" + pin + ") - requires 13 digits");

			Date hDate;
			hDate.day = stoi(data[5]);
			hDate.month = stoi(data[6]);
			hDate.year = stoi(data[7]);
			if (data.size() > 8)
				specificData = data[8];
			else
				specificData = "";
			shared_ptr<Employee> emp = EmployeeFactory::createEmployee(type, firstName, lastName, pin, city, hDate, specificData);

			addEmployee(emp);

			successCount++;
		}
		catch (const std::invalid_argument &e)
		{
			cerr << "[ERROR] Line " << lineCount << ": Invalid date format (text found in day/month/year columns)" << endl;
		}
		catch (const std::out_of_range &e)
		{
			cerr << "[ERROR] Line " << lineCount << ": Date value too large (Out of Range)" << endl;
		}
		catch (const std::exception &e)
		{
			cerr << "[ERROR] Line " << lineCount << ": " << e.what() << endl;
		}
	}
	f.close();
	cout << ">> " << successCount << " employees succesfully loaded\n";
}

void Service::loadRequestFromFile(const string &filename)
{
	ifstream f(filename);
	if (!f.is_open())
	{
		cerr << "CRITICAL ERROR: Couldnt open file: " << filename << endl;
		return;
	}
	string line;
	int lineCount = 0, successCount = 0, rejectedCount = 0;
	cout << "\n=== LOADING REQUESTS FROM " << filename << " ===" << endl;

	while (getline(f, line))
	{
		lineCount++;
		if (line.empty())
			continue;

		try
		{
			vector<string> data = splitCSVLine(line);

			if (data.size() < 9)
				throw runtime_error("Insufficent data on line");

			int id = stoi(data[0]);
			string type = data[1];
			string brand = data[2];
			string model = data[3];
			int year = stoi(data[4]);
			float price = stof(data[5]);
			string tmstmp = data[6];
			int complexity = stoi(data[7]);
			string specificData = data[8];

			shared_ptr<Appliance> app = nullptr;
			try
			{
				app = ApplianceFactory::createAppliance(type, brand, model, year, price, specificData);
			}
			catch (const exception &e)
			{
				cout << "[WARNING] Line " << lineCount << ": " << e.what() << endl;
			}

			auto req = make_shared<Request>(id, brand, model, app, tmstmp, complexity);

			addRequest(req);
			if (req->getStatus() == "ACCEPTED")
				successCount++;
			else
				rejectedCount++;
		}
		catch (const std::invalid_argument &e)
		{
			cerr << "[ERROR] Line " << lineCount << ": Invalid numerical format (text in numeric column)" << endl;
		}
		catch (const std::out_of_range &e)
		{
			cerr << "[ERROR] Line " << lineCount << ": Number too big" << endl;
		}
		catch (const std::exception &e)
		{
			cerr << "[ERROR] Line " << lineCount << ": " << e.what() << endl;
		}
	}
	f.close();
	cout << ">> Loaded: " << successCount << " Active Requests, " << rejectedCount << " Rejected Requests.\n";
}

Service &Service::getInstance() /// Singleton
{
	static Service instance;
	return instance;
}