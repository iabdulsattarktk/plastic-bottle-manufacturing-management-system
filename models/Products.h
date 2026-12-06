#ifndef PRODUCT_H
#define PRODUCT_H

#include <iostream>
#include <string>
using namespace std;

class Product  // product class 
{
private:   // private data members 
  int productID;
  string productName;
  int capacity;
  double unitPrice;
  int stockQuantity;

public:
  Product(int id, string name, int cap, double price, int stock) 
  {
    productID = id;   // Product calss constructure and validation of constructure 
    productName = name;
    if (cap > 0)
    {
      capacity = cap;
    }
    else
    {
      capacity = 0;
    }

    if (price >= 0)
    {
      unitPrice = price;
    }

    else
    {
      unitPrice = 0;
    }

    if (stock >= 0)
    {
      stockQuantity = stock;
    }
    else
    {
      stockQuantity = 0;
    }
  }

// ========getters=========
  int getProductID() const
  {
    return productID;
  }

  string getProductName() const
  {
    return productName;
  }

  int getCapacity() const
  {
    return capacity;
  }

  double getunitPrice() const
  {
    return unitPrice;
  }

  int getStockQuantity() const
  {
    return stockQuantity;
  }

  // ========setters=========

  // Setter Functions

  void setProductName(string name)
  {
    if (name != "")
      productName = name;
  }

  void setCapacity(int cap)
  {
    if (cap > 0)
      capacity = cap;
  }

  void setUnitPrice(double price)
  {
    if (price >= 0)
      unitPrice = price;
  }

  void setStockQuantity(int stock)
  {
    if (stock >= 0)
      stockQuantity = stock;
  }
  
//=====Display Function========
  void displayProduct() 
  {
    cout << "\n--- Product Details ---" << endl;
    cout << "Product ID: " << productID << endl;
    cout << "Product Name: " << productName << endl;
    cout << "Capacity: " << capacity << " ml" << endl;
    cout << "Unit Price: " << unitPrice << endl;
    cout << "Stock Quantity: " << stockQuantity << endl;
  }
};

#endif