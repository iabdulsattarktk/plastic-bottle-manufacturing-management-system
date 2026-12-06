
#ifndef RAWMATERIALLIST_H
#define RAWMATERIALLIST_H

#include <iostream>
#include "../models/RawMaterial.h"

using namespace std;

// Linked List Node
struct RawMaterialNode
{
  RawMaterial data;
  RawMaterialNode *next;

  RawMaterialNode(const RawMaterial &material)
      : data(material), next(NULL)
  {
  }
};

class RawMaterialList
{
private:
  RawMaterialNode *head;

public:
  // Constructor
  RawMaterialList()
  {
    head = NULL;
  }

  // Insert Raw Material
  bool insertMaterial(const RawMaterial &material)
  {
    RawMaterialNode *current = head;

    // Check duplicate ID
    while (current != NULL)
    {
      if (current->data.getMaterialID() ==
          material.getMaterialID())
      {
        cout << "\nDuplicate Material ID! Cannot insert.\n";
        return false;
      }

      current = current->next;
    }

    RawMaterialNode *newNode = new RawMaterialNode(material);

    if (head == NULL)
    {
      head = newNode;
    }
    else
    {
      current = head;

      while (current->next != NULL)
      {
        current = current->next;
      }

      current->next = newNode;
    }

    cout << "\nRaw Material inserted successfully!\n";
    return true;
  }

  // Search Raw Material
  bool searchMaterial(int id)
  {
    RawMaterialNode *current = head;

    while (current != NULL)
    {
      if (current->data.getMaterialID() == id)
      {
        cout << "\nRaw Material Found!\n";
        current->data.displayMaterial();
        return true;
      }

      current = current->next;
    }

    cout << "\nRaw Material not found!\n";
    return false;
  }

  // Delete Raw Material
  bool deleteMaterial(int id)
  {
    if (head == NULL)
    {
      cout << "\nRaw Material List is empty!\n";
      return false;
    }

    RawMaterialNode *current = head;
    RawMaterialNode *previous = NULL;

    while (current != NULL &&
           current->data.getMaterialID() != id)
    {
      previous = current;
      current = current->next;
    }

    if (current == NULL)
    {
      cout << "\nRaw Material not found!\n";
      return false;
    }

    if (previous == NULL)
    {
      head = current->next;
    }
    else
    {
      previous->next = current->next;
    }

    delete current;

    cout << "\nRaw Material deleted successfully!\n";
    return true;
  }

  // Display All Raw Materials
  void displayList()
  {
    if (head == NULL)
    {
      cout << "\nRaw Material List is empty!\n";
      return;
    }

    cout << "\n--- Raw Material Linked List ---\n";

    RawMaterialNode *current = head;

    while (current != NULL)
    {
      current->data.displayMaterial();
      current = current->next;
    }
  }

  // Count Raw Materials
  int countMaterials()
  {
    int count = 0;
    RawMaterialNode *current = head;

    while (current != NULL)
    {
      count++;
      current = current->next;
    }

    return count;
  }

  // Destructor
  ~RawMaterialList()
  {
    RawMaterialNode *current = head;

    while (current != NULL)
    {
      RawMaterialNode *temp = current;
      current = current->next;
      delete temp;
    }

    head = NULL;
  }
};

#endif
