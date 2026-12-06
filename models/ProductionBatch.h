
#ifndef PRODUCTIONBATCH_H
#define PRODUCTIONBATCH_H

#include <iostream>
#include <string>
using namespace std;

class ProductionBatch
{
private:
  int batchID;
  int productID;
  int producedQuantity;
  string productionDate;
  string status;

public:
  // Constructor
  ProductionBatch(int bID, int pID, int quantity,
                  string date, string batchStatus)
  {
    batchID = bID;
    productID = pID;
    producedQuantity = (quantity > 0) ? quantity : 0;
    productionDate = date;
    status = batchStatus;
  }

  // Getter Functions
  int getBatchID() const
  {
    return batchID;
  }

  int getProductID() const
  {
    return productID;
  }

  int getProducedQuantity() const
  {
    return producedQuantity;
  }

  string getProductionDate() const
  {
    return productionDate;
  }

  string getStatus() const
  {
    return status;
  }

  // Setter Functions
  void setProducedQuantity(int quantity)
  {
    if (quantity > 0)
      producedQuantity = quantity;
  }

  void setProductionDate(string date)
  {
    if (date != "")
      productionDate = date;
  }

  void setStatus(string batchStatus)
  {
    if (batchStatus == "Pending" ||
        batchStatus == "Approved" ||
        batchStatus == "Rejected")
    {
      status = batchStatus;
    }
  }

  // Display Function
  void displayBatch() const
  {
    cout << "\n--- Production Batch Details ---" << endl;
    cout << "Batch ID: " << batchID << endl;
    cout << "Product ID: " << productID << endl;
    cout << "Produced Quantity: " << producedQuantity << endl;
    cout << "Production Date: " << productionDate << endl;
    cout << "Batch Status: " << status << endl;
  }
};

#endif
