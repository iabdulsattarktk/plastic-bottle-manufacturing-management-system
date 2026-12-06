
#ifndef CUSTOMERORDERFILE_H
#define CUSTOMERORDERFILE_H

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>

#include "../models/CustomerOrder.h"
#include "../structures/OrderQueue.h"

using namespace std;

const string CUSTOMER_ORDER_FILE = "../data/orders.txt";

inline bool isValidOrderInteger(const string &value, int &number)
{
  stringstream ss(value);
  char extra;

  if (!(ss >> number))
    return false;

  if (ss >> extra)
    return false;

  return true;
}

inline bool orderIDExistsInFile(int id)
{
  ifstream file(CUSTOMER_ORDER_FILE.c_str());
  string line;

  while (getline(file, line))
  {
    stringstream ss(line);
    string field;

    if (getline(ss, field, '|'))
    {
      int existingID;

      if (isValidOrderInteger(field, existingID) &&
          existingID == id)
        return true;
    }
  }

  return false;
}

inline bool saveOrder(const CustomerOrder &order)
{
  if (order.getOrderID() <= 0 ||
      order.getCustomerID() <= 0 ||
      order.getProductID() <= 0 ||
      order.getOrderQuantity() <= 0 ||
      order.getOrderDate().empty() ||
      (order.getStatus() != "Pending" &&
       order.getStatus() != "Processing" &&
       order.getStatus() != "Completed" &&
       order.getStatus() != "Cancelled"))
  {
    cout << "\nInvalid Customer Order Record!" << endl;
    return false;
  }

  if (orderIDExistsInFile(order.getOrderID()))
  {
    cout << "\nOrder ID Already Exists!" << endl;
    return false;
  }

  ofstream file(CUSTOMER_ORDER_FILE.c_str(), ios::app);

  if (!file)
  {
    cout << "\nUnable to Open Customer Order File!" << endl;
    return false;
  }

  file << order.getOrderID() << "|"
       << order.getCustomerID() << "|"
       << order.getProductID() << "|"
       << order.getOrderQuantity() << "|"
       << order.getOrderDate() << "|"
       << order.getStatus() << endl;

  if (!file)
  {
    cout << "\nError Saving Customer Order!" << endl;
    return false;
  }

  file.close();

  cout << "\nCustomer Order Saved Successfully!" << endl;
  return true;
}

inline bool deleteFirstOrderFromFile()
{
  ifstream input(CUSTOMER_ORDER_FILE.c_str());
  if (!input)
    return false;

  string line;
  if (!getline(input, line))
  {
    input.close();
    return false;
  }

  string keptRecords;
  while (getline(input, line))
    keptRecords += line + "\n";
  input.close();

  ofstream output(CUSTOMER_ORDER_FILE.c_str(), ios::trunc);
  if (!output)
    return false;

  output << keptRecords;
  output.close();
  return true;
}

inline void displaySavedOrders()
{
  ifstream file(CUSTOMER_ORDER_FILE.c_str());

  if (!file)
  {
    cout << "\nNo Customer Order File Found!" << endl;
    return;
  }

  string line;
  bool found = false;

  cout << "\n--- Saved Customer Orders ---" << endl;

  while (getline(file, line))
  {
    stringstream ss(line);

    string id, customerID, productID;
    string quantity, date, status, extra;

    if (!(getline(ss, id, '|') &&
          getline(ss, customerID, '|') &&
          getline(ss, productID, '|') &&
          getline(ss, quantity, '|') &&
          getline(ss, date, '|') &&
          getline(ss, status, '|')) ||
        (ss >> extra))
    {
      continue;
    }

    int oID, cID, pID, qty;

    if (!isValidOrderInteger(id, oID) ||
        !isValidOrderInteger(customerID, cID) ||
        !isValidOrderInteger(productID, pID) ||
        !isValidOrderInteger(quantity, qty) ||
        oID <= 0 || cID <= 0 || pID <= 0 ||
        qty <= 0 || date.empty() ||
        (status != "Pending" &&
         status != "Processing" &&
         status != "Completed" &&
         status != "Cancelled"))
    {
      continue;
    }

    CustomerOrder order(oID, cID, pID, qty, date, status);
    order.displayOrder();

    found = true;
  }

  if (!found)
    cout << "\nNo Valid Customer Orders Found!" << endl;

  file.close();
}

inline void loadOrders(OrderQueue &queue)
{
  ifstream file(CUSTOMER_ORDER_FILE.c_str());

  if (!file)
  {
    cout << "\nNo Customer Order File Found!" << endl;
    return;
  }

  string line;
  int loaded = 0;
  int skipped = 0;

  while (getline(file, line))
  {
    stringstream ss(line);

    string id, customerID, productID;
    string quantity, date, status, extra;

    if (!(getline(ss, id, '|') &&
          getline(ss, customerID, '|') &&
          getline(ss, productID, '|') &&
          getline(ss, quantity, '|') &&
          getline(ss, date, '|') &&
          getline(ss, status, '|')) ||
        (ss >> extra))
    {
      skipped++;
      continue;
    }

    int oID, cID, pID, qty;

    if (!isValidOrderInteger(id, oID) ||
        !isValidOrderInteger(customerID, cID) ||
        !isValidOrderInteger(productID, pID) ||
        !isValidOrderInteger(quantity, qty) ||
        oID <= 0 || cID <= 0 || pID <= 0 ||
        qty <= 0 || date.empty() ||
        (status != "Pending" &&
         status != "Processing" &&
         status != "Completed" &&
         status != "Cancelled"))
    {
      skipped++;
      continue;
    }

    CustomerOrder order(oID, cID, pID, qty, date, status);

    if (queue.enqueue(order))
      loaded++;
    else
      skipped++;
  }

  file.close();

  cout << "\nCustomer Order Loading Complete!" << endl;
  cout << "Successfully Loaded: " << loaded << endl;
  cout << "Skipped Records: " << skipped << endl;
}

#endif
