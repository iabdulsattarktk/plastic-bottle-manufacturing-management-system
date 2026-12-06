
#ifndef CUSTOMERHASHTABLE_H
#define CUSTOMERHASHTABLE_H

#include <iostream>
#include "../models/Customer.h"

using namespace std;

// Hash Table Node
struct CustomerNode
{
  Customer data;
  CustomerNode *next;

  CustomerNode(const Customer &customer)
      : data(customer), next(NULL)
  {
  }
};

// Hash Table Class
class CustomerHashTable
{
private:
  static const int TABLE_SIZE = 10;

  CustomerNode *table[TABLE_SIZE];

  // Hash Function
  int hashFunction(int id)
  {
    return id % TABLE_SIZE;
  }

  // Free Linked List at an Index
  void destroyChain(CustomerNode *current)
  {
    while (current != NULL)
    {
      CustomerNode *temp = current;
      current = current->next;
      delete temp;
    }
  }

public:
  // Constructor
  CustomerHashTable()
  {
    for (int i = 0; i < TABLE_SIZE; i++)
    {
      table[i] = NULL;
    }
  }

  // Check Whether Customer Exists
  bool containsCustomer(int id)
  {
    if (id <= 0)
    {
      return false;
    }

    int index = hashFunction(id);
    CustomerNode *current = table[index];

    while (current != NULL)
    {
      if (current->data.getCustomerID() == id)
      {
        return true;
      }

      current = current->next;
    }

    return false;
  }

  // Insert Customer
  bool insertCustomer(const Customer &customer)
  {
    int id = customer.getCustomerID();

    if (id <= 0)
    {
      cout << "\nInvalid Customer ID!\n";
      return false;
    }

    int index = hashFunction(id);

    CustomerNode *current = table[index];

    // Check Duplicate Customer ID
    while (current != NULL)
    {
      if (current->data.getCustomerID() == id)
      {
        cout << "\nDuplicate Customer ID! Cannot insert.\n";
        return false;
      }

      current = current->next;
    }

    CustomerNode *newNode = new CustomerNode(customer);

    // Insert at Beginning of Chain
    newNode->next = table[index];
    table[index] = newNode;

    cout << "\nCustomer inserted successfully!\n";
    return true;
  }

  // Search Customer
  void searchCustomer(int id)
  {
    if (id <= 0)
    {
      cout << "\nInvalid Customer ID!\n";
      return;
    }

    int index = hashFunction(id);

    CustomerNode *current = table[index];

    while (current != NULL)
    {
      if (current->data.getCustomerID() == id)
      {
        cout << "\nCustomer Found!\n";
        current->data.displayCustomer();
        return;
      }

      current = current->next;
    }

    cout << "\nCustomer not found!\n";
  }

  // Display All Customers
  void displayCustomers()
  {
    bool empty = true;

    cout << "\n--- Customer Hash Table ---\n";

    for (int i = 0; i < TABLE_SIZE; i++)
    {
      cout << "\nIndex " << i << ": ";

      CustomerNode *current = table[i];

      if (current == NULL)
      {
        cout << "Empty";
      }

      while (current != NULL)
      {
        empty = false;

        cout << "\n";
        current->data.displayCustomer();

        current = current->next;
      }
    }

    if (empty)
    {
      cout << "\nNo customers available!\n";
    }
  }

  // Count Customers
  int countCustomers()
  {
    int count = 0;

    for (int i = 0; i < TABLE_SIZE; i++)
    {
      CustomerNode *current = table[i];

      while (current != NULL)
      {
        count++;
        current = current->next;
      }
    }

    return count;
  }

  // Destructor
  ~CustomerHashTable()
  {
    for (int i = 0; i < TABLE_SIZE; i++)
    {
      destroyChain(table[i]);
      table[i] = NULL;
    }
  }
};

#endif
