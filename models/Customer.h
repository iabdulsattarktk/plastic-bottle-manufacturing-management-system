
#ifndef CUSTOMER_H
#define CUSTOMER_H

#include <iostream>
#include <string>
using namespace std;

class Customer
{
private:
  int customerID;
  string companyName;
  string contactPerson;
  string phoneNumber;
  string address;

public:
  // Constructor
  Customer(int id, string company, string contact,
           string phone, string companyAddress)
  {
    customerID = id;
    companyName = company;
    contactPerson = contact;
    phoneNumber = phone;
    address = companyAddress;
  }

  // Getter Functions
  int getCustomerID() const
  {
    return customerID;
  }

  string getCompanyName()const
  {
    return companyName;
  }

  string getContactPerson()const
  {
    return contactPerson;
  }

  string getPhoneNumber()const
  {
    return phoneNumber;
  }

  string getAddress()const
  {
    return address;
  }

  // Setter Functions
  void setCompanyName(string company)
  {
    if (company != "")
      companyName = company;
  }

  void setContactPerson(string contact)
  {
    if (contact != "")
      contactPerson = contact;
  }

  void setPhoneNumber(string phone)
  {
    if (phone != "")
      phoneNumber = phone;
  }

  void setAddress(string companyAddress)
  {
    if (companyAddress != "")
      address = companyAddress;
  }

  // Display Function
  void displayCustomer()
  {
    cout << "\n--- Customer Details ---" << endl;
    cout << "Customer ID: " << customerID << endl;
    cout << "Company Name: " << companyName << endl;
    cout << "Contact Person: " << contactPerson << endl;
    cout << "Phone Number: " << phoneNumber << endl;
    cout << "Address: " << address << endl;
  }
};

#endif
