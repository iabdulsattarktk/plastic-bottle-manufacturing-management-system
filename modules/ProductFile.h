
#ifndef PRODUCTFILE_H
#define PRODUCTFILE_H

#include <iostream>
#include <fstream>
#include <string>
#include "../models/Products.h"
#include <sstream>
#include "../structures/ProductInventory.h"

using namespace std;

class ProductFile
{
private:
  const string fileName = "../data/products.txt";

  bool productIDExists(int id)
  {
    ifstream file(fileName.c_str());
    if (!file)
      return false;

    string line;
    while (getline(file, line))
    {
      stringstream ss(line);
      string savedID;
      getline(ss, savedID, '|');

      int existingID;
      stringstream idStream(savedID);
      if ((idStream >> existingID) && (idStream >> ws).eof())
      {
        if (existingID == id)
          return true;
      }
    }
    return false;
  }

public:
  // Save Product to File
  bool saveProduct(const Product &product)
  {
    if (product.getProductID() <= 0 ||
        product.getCapacity() <= 0 ||
        product.getunitPrice() < 0 ||
        product.getStockQuantity() < 0 ||
        product.getProductName().empty())
    {
      cout << "\nInvalid Product Record!\n";
      return false;
    }

    if (productIDExists(product.getProductID()))
    {
      cout << "\nProduct ID already exists in file!\n";
      return false;
    }

    ofstream file(fileName.c_str(), ios::app);

    if (!file)
    {
      cout << "\nError opening products file!\n";
      return false;
    }

    file << product.getProductID() << "|"
         << product.getProductName() << "|"
         << product.getCapacity() << "|"
         << product.getunitPrice() << "|"
         << product.getStockQuantity() << endl;

    file.close();

    if (!file)
    {
      cout << "\nError saving product!\n";
      return false;
    }

    cout << "\nProduct saved to file successfully!\n";
    return true;
  }

  bool deleteProduct(int id)
  {
    ifstream input(fileName.c_str());
    if (!input)
    {
      cout << "\nProducts file not found!\n";
      return false;
    }

    string line;
    bool deleted = false;
    string keptRecords;

    while (getline(input, line))
    {
      stringstream ss(line);
      string savedID;
      getline(ss, savedID, '|');

      int existingID;
      stringstream idStream(savedID);
      if ((idStream >> existingID) && (idStream >> ws).eof() &&
          existingID == id)
      {
        deleted = true;
      }
      else
      {
        keptRecords += line + "\n";
      }
    }
    input.close();

    if (!deleted)
      return false;

    ofstream output(fileName.c_str(), ios::trunc);
    if (!output)
    {
      cout << "\nError updating products file!\n";
      return false;
    }
    output << keptRecords;
    output.close();

    return true;
  }

  // Load Products from File into BST
  void loadProducts(ProductInventory &inventory)
  {
    ifstream file(fileName.c_str());

    if (!file)
    {
      cout << "\nProducts file not found!\n";
      return;
    }

    string line;
    int loadedCount = 0;

    cout << "\n--- Loading Products into Inventory ---\n";

    while (getline(file, line))
    {
      stringstream ss(line);

      string id, name, capacity, price, stock;

      getline(ss, id, '|');
      getline(ss, name, '|');
      getline(ss, capacity, '|');
      getline(ss, price, '|');
      getline(ss, stock, '|');

      if (id.empty() || name.empty() ||
          capacity.empty() || price.empty() || stock.empty())
      {
        cout << "\nInvalid Product Record Skipped!\n";
        continue;
      }

      int productID;
      int productCapacity;
      double productPrice;
      int productStock;

      if (!(stringstream(id) >> productID) ||
          !(stringstream(capacity) >> productCapacity) ||
          !(stringstream(price) >> productPrice) ||
          !(stringstream(stock) >> productStock) ||
          productID <= 0 || productCapacity <= 0 ||
          productPrice < 0 || productStock < 0)
      {
        cout << "\nInvalid Product Numeric Data Skipped!\n";
        continue;
      }

      Product product(
          productID,
          name,
          productCapacity,
          productPrice,
          productStock);

      if (inventory.insertProduct(product))
      {
        loadedCount++;
      }
    }

    file.close();

    cout << "\nTotal Products Loaded: "
         << loadedCount << endl;
  }

  // Display All Saved Products
  void displaySavedProducts()
  {
    ifstream file(fileName.c_str());

    if (!file)
    {
      cout << "\nProducts file not found!\n";
      return;
    }

    string line;

    cout << "\n--- Saved Products ---\n";

    while (getline(file, line))
    {
      cout << line << endl;
    }

    file.close();
  }
};

#endif
