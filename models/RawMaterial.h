
#ifndef RAWMATERIAL_H
#define RAWMATERIAL_H

#include <iostream>
#include <string>
using namespace std;

class RawMaterial
{
private:
  int materialID;
  string materialName;
  double quantity;
  double unitPrice;
  string unit;

public:
  // Constructor
  RawMaterial(int id, string name, double qty,
              double price, string measurementUnit)
  {
    materialID = id;
    materialName = name;
    quantity = (qty >= 0) ? qty : 0;
    unitPrice = (price >= 0) ? price : 0;
    unit = measurementUnit;
  }

  // Getter Functions
  int getMaterialID() const
  {
    return materialID;
  }

  string getMaterialName() const
  {
    return materialName;
  }

  double getQuantity() const
  {
    return quantity;
  }

  double getUnitPrice() const
  {
    return unitPrice;
  }

  string getUnit() const
  {
    return unit;
  }

  // Display Function
  void displayMaterial() const
  {
    cout << "\n--- Raw Material Details ---" << endl;
    cout << "Material ID: " << materialID << endl;
    cout << "Material Name: " << materialName << endl;
    cout << "Quantity: " << quantity << " " << unit << endl;
    cout << "Unit Price: " << unitPrice << endl;
  }

  // Setter Functions
  void setMaterialName(string name)
  {
    if (name != "")
      materialName = name;
  }

  void setQuantity(double qty)
  {
    if (qty >= 0)
      quantity = qty;
  }

  void setUnitPrice(double price)
  {
    if (price >= 0)
      unitPrice = price;
  }

  void setUnit(string measurementUnit)
  {
    if (measurementUnit != "")
      unit = measurementUnit;
  }
};

#endif
