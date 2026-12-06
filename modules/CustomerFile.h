
#ifndef CUSTOMERFILE_H
#define CUSTOMERFILE_H

#include <iostream>
#include <fstream>
#include <string>
#include <sstream>

#include "../models/Customer.h"
#include "../structures/CustomerHashTable.h"

using namespace std;

class CustomerFile
{
private:
  const string fileName = "../data/customers.txt";

  bool customerIDExists(int id)
  {
    ifstream file(fileName.c_str());
    if (!file)
      return false;

    string line;
    while (getline(file, line))
    {
      stringstream ss(line);
      string savedID;
      getline(ss, savedID, '|');

      int existingID;
      stringstream idStream(savedID);
      if ((idStream >> existingID) && (idStream >> ws).eof() &&
          existingID == id)
        return true;
    }
    return false;
  }

public:
  // Save Customer to File
  bool saveCustomer(const Customer &customer)
  {
    if (customer.getCustomerID() <= 0 ||
        customer.getCompanyName().empty() ||
        customer.getContactPerson().empty() ||
        customer.getPhoneNumber().empty() ||
        customer.getAddress().empty())
    {
      cout << "\nInvalid Customer Record!\n";
      return false;
    }

    if (customerIDExists(customer.getCustomerID()))
    {
      cout << "\nCustomer ID already exists in file!\n";
      return false;
    }

    ofstream file(fileName.c_str(), ios::app);

    if (!file)
    {
      cout << "\nError opening customers file!\n";
      return false;
    }

    file << customer.getCustomerID() << "|"
         << customer.getCompanyName() << "|"
         << customer.getContactPerson() << "|"
         << customer.getPhoneNumber() << "|"
         << customer.getAddress() << endl;

    file.close();

    if (!file)
    {
      cout << "\nError saving customer!\n";
      return false;
    }

    cout << "\nCustomer saved to file successfully!\n";
    return true;
  }

  // Display Saved Customers
  void displaySavedCustomers()
  {
    ifstream file(fileName.c_str());

    if (!file)
    {
      cout << "\nCustomers file not found!\n";
      return;
    }

    string line;
    int count = 0;

    cout << "\n--- Saved Customers ---\n";

    while (getline(file, line))
    {
      cout << line << endl;
      count++;
    }

    if (count == 0)
    {
      cout << "No customer records found!\n";
    }

    file.close();
  }

  // Load Customers into Hash Table
  void loadCustomers(CustomerHashTable &customerTable)
  {
    ifstream file(fileName.c_str());

    if (!file)
    {
      cout << "\nCustomers file not found!\n";
      return;
    }

    string line;
    int loadedCount = 0;
    int skippedCount = 0;

    cout << "\n--- Loading Customers ---\n";

    while (getline(file, line))
    {
      stringstream ss(line);

      string id, company, contact, phone, address;

      getline(ss, id, '|');
      getline(ss, company, '|');
      getline(ss, contact, '|');
      getline(ss, phone, '|');
      getline(ss, address);

      if (id.empty() || company.empty() ||
          contact.empty() || phone.empty() || address.empty())
      {
        cout << "\nInvalid Customer Record Skipped!\n";
        skippedCount++;
        continue;
      }

      stringstream idStream(id);
      int customerID;

      if (!(idStream >> customerID) ||
          !(idStream >> ws).eof())
      {
        cout << "\nInvalid Customer ID! Record Skipped.\n";
        skippedCount++;
        continue;
      }

      Customer customer(
          customerID,
          company,
          contact,
          phone,
          address);

      if (customerTable.insertCustomer(customer))
      {
        loadedCount++;
      }
      else
      {
        skippedCount++;
      }
    }

    file.close();

    cout << "\nTotal Customers Loaded: " << loadedCount << endl;
    cout << "Total Records Skipped: " << skippedCount << endl;
  }
};

#endif
