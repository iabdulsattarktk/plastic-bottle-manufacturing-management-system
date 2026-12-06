
#ifndef ORDERQUEUE_H
#define ORDERQUEUE_H

#include <iostream>
#include "../models/CustomerOrder.h"

using namespace std;

struct OrderNode
{
  CustomerOrder data;
  OrderNode *next;

  OrderNode(const CustomerOrder &order)
      : data(order), next(NULL)
  {
  }
};

class OrderQueue
{
private:
  OrderNode *front;
  OrderNode *rear;

public:
  OrderQueue()
  {
    front = NULL;
    rear = NULL;
  }

  bool searchOrder(int id) const
  {
    OrderNode *temp = front;

    while (temp != NULL)
    {
      if (temp->data.getOrderID() == id)
        return true;

      temp = temp->next;
    }

    return false;
  }

  bool enqueue(const CustomerOrder &order)
  {
    if (searchOrder(order.getOrderID()))
    {
      cout << "\nDuplicate Order ID! Cannot insert." << endl;
      return false;
    }

    OrderNode *newNode = new OrderNode(order);

    if (front == NULL)
    {
      front = newNode;
      rear = newNode;
      return true;
    }

    rear->next = newNode;
    rear = newNode;

    return true;
  }

  void dequeue()
  {
    if (front == NULL)
    {
      cout << "\nQueue is empty! No order to process.\n";
      return;
    }

    OrderNode *temp = front;
    front = front->next;

    delete temp;

    if (front == NULL)
      rear = NULL;

    cout << "\nOrder processed successfully!\n";
  }

  void displayQueue() const
  {
    if (front == NULL)
    {
      cout << "\nQueue is empty!\n";
      return;
    }

    OrderNode *temp = front;

    while (temp != NULL)
    {
      temp->data.displayOrder();
      cout << "------------------------" << endl;
      temp = temp->next;
    }
  }

  void peek() const
  {
    if (front == NULL)
    {
      cout << "\nQueue is empty! No order available.\n";
      return;
    }

    cout << "\n--- Next Order to Process ---\n";
    front->data.displayOrder();
  }

  int countOrders() const
  {
    int count = 0;
    OrderNode *temp = front;

    while (temp != NULL)
    {
      count++;
      temp = temp->next;
    }

    return count;
  }

  ~OrderQueue()
  {
    while (front != NULL)
    {
      OrderNode *temp = front;
      front = front->next;
      delete temp;
    }

    rear = NULL;
  }
};

#endif
