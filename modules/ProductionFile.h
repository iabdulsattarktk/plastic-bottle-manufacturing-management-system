
#ifndef PRODUCTIONFILE_H
#define PRODUCTIONFILE_H

#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <climits>

#include "../models/ProductionBatch.h"
#include "../structures/ProductionList.h"

using namespace std;

class ProductionFile
{
private:
  const string fileName = "../data/production.txt";

  // Check whether Batch ID already exists in file
  bool batchIDExists(int id)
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

      if ((idStream >> existingID) &&
          (idStream >> ws).eof())
      {
        if (existingID == id)
        {
          file.close();
          return true;
        }
      }
    }

    file.close();
    return false;
  }

  // Safely parse an integer
  bool parseInteger(const string &value, int &number)
  {
    stringstream ss(value);

    if (!(ss >> number))
      return false;

    ss >> ws;
    return ss.eof();
  }

public:
  bool deleteBatch(int id)
  {
    ifstream input(fileName.c_str());
    if (!input)
      return false;

    bool deleted = false;
    string keptRecords;
    string line;
    while (getline(input, line))
    {
      stringstream ss(line);
      string savedID;
      getline(ss, savedID, '|');

      int existingID;
      stringstream idStream(savedID);
      if ((idStream >> existingID) && (idStream >> ws).eof() &&
          existingID == id)
        deleted = true;
      else
        keptRecords += line + "\n";
    }
    input.close();

    if (!deleted)
      return false;

    ofstream output(fileName.c_str(), ios::trunc);
    if (!output)
      return false;
    output << keptRecords;
    output.close();
    return true;
  }

  // Save Production Batch
  bool saveBatch(const ProductionBatch &batch)
  {
    if (batchIDExists(batch.getBatchID()))
    {
      cout << "\nBatch ID already exists in file!\n";
      return false;
    }

    ofstream file(fileName.c_str(), ios::app);

    if (!file)
    {
      cout << "\nError opening production file!\n";
      return false;
    }

    file << batch.getBatchID() << "|"
         << batch.getProductID() << "|"
         << batch.getProducedQuantity() << "|"
         << batch.getProductionDate() << "|"
         << batch.getStatus() << endl;

    file.close();

    if (!file)
    {
      cout << "\nError saving production batch!\n";
      return false;
    }

    cout << "\nProduction Batch saved successfully!\n";
    return true;
  }

  // Display Saved Batches
  void displaySavedBatches()
  {
    ifstream file(fileName.c_str());

    if (!file)
    {
      cout << "\nProduction file not found!\n";
      return;
    }

    string line;
    int count = 0;

    cout << "\n--- Saved Production Batches ---\n";

    while (getline(file, line))
    {
      cout << line << endl;
      count++;
    }

    if (count == 0)
      cout << "No production records found!\n";

    file.close();
  }

  // Load Batches into Production Linked List
  void loadBatches(ProductionList &productionList)
  {
    ifstream file(fileName.c_str());

    if (!file)
    {
      cout << "\nProduction file not found!\n";
      return;
    }

    string line;
    int loadedCount = 0;
    int skippedCount = 0;

    cout << "\n--- Loading Production Batches ---\n";

    while (getline(file, line))
    {
      stringstream ss(line);

      string batchIDText;
      string productIDText;
      string quantityText;
      string date;
      string status;

      getline(ss, batchIDText, '|');
      getline(ss, productIDText, '|');
      getline(ss, quantityText, '|');
      getline(ss, date, '|');
      getline(ss, status);

      int batchID;
      int productID;
      int quantity;

      if (batchIDText.empty() ||
          productIDText.empty() ||
          quantityText.empty() ||
          date.empty() ||
          status.empty() ||
          !parseInteger(batchIDText, batchID) ||
          !parseInteger(productIDText, productID) ||
          !parseInteger(quantityText, quantity) ||
          batchID <= 0 ||
          productID <= 0 ||
          quantity <= 0 ||
          (status != "Pending" &&
           status != "Approved" &&
           status != "Rejected"))
      {
        cout << "\nInvalid Production Record Skipped!\n";
        skippedCount++;
        continue;
      }

      ProductionBatch batch(
          batchID,
          productID,
          quantity,
          date,
          status);

      if (productionList.insertAtEnd(batch))
      {
        loadedCount++;
      }
      else
      {
        skippedCount++;
      }
    }

    file.close();

    cout << "\nTotal Production Batches Loaded: "
         << loadedCount << endl;

    cout << "Total Records Skipped: "
         << skippedCount << endl;
  }
};

#endif
