
#ifndef UNDOSTACK_H
#define UNDOSTACK_H

#include <iostream>
#include <string>
#include "../models/Products.h"
#include "ProductInventory.h"

using namespace std;

// Operation Types
enum OperationType
{
  ADD_PRODUCT,
  DELETE_PRODUCT
};

// Node Structure
struct StackNode
{
  OperationType type;
  Product product;
  StackNode *next;

  StackNode(OperationType t, const Product &p)
      : type(t), product(p), next(NULL)
  {
  }
};

// Stack Class
class UndoStack
{
private:
  StackNode *top;

public:
  // Constructor
  UndoStack()
  {
    top = NULL;
  }

  // Push Operation
  void push(OperationType type, const Product &product)
  {
    StackNode *newNode = new StackNode(type, product);

    newNode->next = top;
    top = newNode;

    cout << "\nOperation added to Undo Stack!\n";
  }

  // Pop Operation
  bool pop(OperationType &type, Product &product)
  {
    if (top == NULL)
    {
      cout << "\nUndo Stack is empty!\n";
      return false;
    }

    StackNode *temp = top;

    type = temp->type;
    product = temp->product;

    top = top->next;
    delete temp;

    return true;
  }

  // Execute Undo Operation
  void undo(ProductInventory &inventory)
  {
    OperationType type;
    Product product(0, "Temporary", 0, 0.0, 0);

    if (!pop(type, product))
    {
      return;
    }

    cout << "\n--- Executing Undo ---\n";

    if (type == ADD_PRODUCT)
    {
      Product removedProduct(0, "Temporary", 0, 0.0, 0);

      if (inventory.deleteProduct(
              product.getProductID(), removedProduct))
      {
        cout << "\nUndo Successful: Added product removed!\n";
      }
      else
      {
        cout << "\nUndo Failed: Product could not be removed!\n";
      }
    }
    else if (type == DELETE_PRODUCT)
    {
      if (inventory.insertProduct(product))
      {
        cout << "\nUndo Successful: Deleted product restored!\n";
      }
      else
      {
        cout << "\nUndo Failed: Product could not be restored!\n";
      }
    }
  }

  // Peek Operation
  void peek()
  {
    if (top == NULL)
    {
      cout << "\nNo operation available to undo!\n";
      return;
    }

    cout << "\nLatest Operation: ";

    if (top->type == ADD_PRODUCT)
      cout << "ADD_PRODUCT\n";
    else
      cout << "DELETE_PRODUCT\n";

    top->product.displayProduct();
  }

  // Display Stack
  void displayStack()
  {
    if (top == NULL)
    {
      cout << "\nUndo Stack is empty!\n";
      return;
    }

    StackNode *temp = top;

    cout << "\n--- Undo Stack (Top to Bottom) ---\n";

    while (temp != NULL)
    {
      if (temp->type == ADD_PRODUCT)
        cout << "ADD_PRODUCT\n";
      else
        cout << "DELETE_PRODUCT\n";

      cout << "Product ID: "
           << temp->product.getProductID() << endl;

      temp = temp->next;
    }
  }

  // Count Operations
  int countOperations()
  {
    int count = 0;
    StackNode *temp = top;

    while (temp != NULL)
    {
      count++;
      temp = temp->next;
    }

    return count;
  }

  // Destructor
  ~UndoStack()
  {
    while (top != NULL)
    {
      StackNode *temp = top;
      top = top->next;
      delete temp;
    }
  }
};

#endif
