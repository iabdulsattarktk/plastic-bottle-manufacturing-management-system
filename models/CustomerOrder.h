
#ifndef CUSTOMERORDER_H
#define CUSTOMERORDER_H

#include <iostream>
#include <string>
using namespace std;

class CustomerOrder
{
private:
  int orderID;
  int customerID;
  int productID;
  int orderQuantity;
  string orderDate;
  string status;

public:
  CustomerOrder(int oID, int cID, int pID,
                int quantity, string date, string orderStatus)
  {
    orderID = oID;
    customerID = cID;
    productID = pID;

    orderQuantity = (quantity > 0) ? quantity : 0;
    orderDate = date;

    if (orderStatus == "Pending" ||
        orderStatus == "Processing" ||
        orderStatus == "Completed" ||
        orderStatus == "Cancelled")
    {
      status = orderStatus;
    }
    else
    {
      status = "Pending";
    }
  }

  int getOrderID() const
  {
    return orderID;
  }

  int getCustomerID() const
  {
    return customerID;
  }

  int getProductID() const
  {
    return productID;
  }

  int getOrderQuantity() const
  {
    return orderQuantity;
  }

  string getOrderDate() const
  {
    return orderDate;
  }

  string getStatus() const
  {
    return status;
  }

  void setOrderQuantity(int quantity)
  {
    if (quantity > 0)
      orderQuantity = quantity;
  }

  void setOrderDate(string date)
  {
    if (date != "")
      orderDate = date;
  }

  void setStatus(string orderStatus)
  {
    if (orderStatus == "Pending" ||
        orderStatus == "Processing" ||
        orderStatus == "Completed" ||
        orderStatus == "Cancelled")
    {
      status = orderStatus;
    }
  }

  void displayOrder() const
  {
    cout << "\n--- Customer Order Details ---" << endl;
    cout << "Order ID: " << orderID << endl;
    cout << "Customer ID: " << customerID << endl;
    cout << "Product ID: " << productID << endl;
    cout << "Order Quantity: " << orderQuantity << endl;
    cout << "Order Date: " << orderDate << endl;
    cout << "Order Status: " << status << endl;
  }
};

#endif
