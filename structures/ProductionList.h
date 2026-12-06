
#ifndef PRODUCTIONLIST_H
#define PRODUCTIONLIST_H

#include <iostream>
#include "../models/ProductionBatch.h"

using namespace std;

// Node Structure
struct Node
{
  ProductionBatch data;
  Node *next;

  Node(const ProductionBatch &batch)
      : data(batch), next(NULL)
  {
  }
};

class ProductionList
{
private:
  Node *head;

public:
  // Constructor
  ProductionList()
  {
    head = NULL;
  }

  // Insert Batch at End
  bool insertAtEnd(const ProductionBatch &batch)
  {
    Node *temp = head;

    // Check Duplicate Batch ID
    while (temp != NULL)
    {
      if (temp->data.getBatchID() == batch.getBatchID())
      {
        cout << "\nDuplicate Batch ID! Cannot insert.\n";
        return false;
      }

      temp = temp->next;
    }

    Node *newNode = new Node(batch);

    if (head == NULL)
    {
      head = newNode;
    }
    else
    {
      temp = head;

      while (temp->next != NULL)
      {
        temp = temp->next;
      }

      temp->next = newNode;
    }

    cout << "\nProduction Batch inserted successfully!\n";
    return true;
  }

  // Display All Production Batches
  void displayList()
  {
    if (head == NULL)
    {
      cout << "\nProduction List is empty!\n";
      return;
    }

    cout << "\n--- Production Batch Linked List ---\n";

    Node *temp = head;

    while (temp != NULL)
    {
      temp->data.displayBatch();
      cout << "------------------------\n";
      temp = temp->next;
    }
  }

  // Search Batch by ID
  bool searchBatch(int id)
  {
    Node *temp = head;

    while (temp != NULL)
    {
      if (temp->data.getBatchID() == id)
      {
        cout << "\nBatch Found!\n";
        temp->data.displayBatch();
        return true;
      }

      temp = temp->next;
    }

    cout << "\nBatch not found!\n";
    return false;
  }

  // Delete Batch by ID
  bool deleteBatch(int id)
  {
    if (head == NULL)
    {
      cout << "\nProduction List is empty!\n";
      return false;
    }

    Node *temp = head;
    Node *previous = NULL;

    while (temp != NULL &&
           temp->data.getBatchID() != id)
    {
      previous = temp;
      temp = temp->next;
    }

    if (temp == NULL)
    {
      cout << "\nBatch not found!\n";
      return false;
    }

    if (previous == NULL)
    {
      head = temp->next;
    }
    else
    {
      previous->next = temp->next;
    }

    delete temp;

    cout << "\nBatch deleted successfully!\n";
    return true;
  }

  // Count Batches
  int countBatches()
  {
    int count = 0;
    Node *temp = head;

    while (temp != NULL)
    {
      count++;
      temp = temp->next;
    }

    return count;
  }

  // Destructor
  ~ProductionList()
  {
    while (head != NULL)
    {
      Node *temp = head;
      head = head->next;
      delete temp;
    }
  }
};

#endif
