
#ifndef RAWMATERIALFILE_H
#define RAWMATERIALFILE_H

#include <iostream>
#include <fstream>
#include <string>
#include <sstream>

#include "../models/RawMaterial.h"
#include "../structures/RawMaterialList.h"

using namespace std;

class RawMaterialFile
{
private:
  const string fileName = "../data/rawmaterials.txt";

  // Check whether Material ID already exists in file
  bool materialIDExists(int id)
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

  // Validate a numeric field
  bool parseNumber(const string &value, double &number)
  {
    stringstream ss(value);

    if (!(ss >> number))
      return false;

    ss >> ws;
    return ss.eof();
  }

public:
  bool deleteMaterial(int id)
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

  // Save Raw Material to File
  bool saveMaterial(const RawMaterial &material)
  {
    if (materialIDExists(material.getMaterialID()))
    {
      cout << "\nMaterial ID already exists in file!\n";
      return false;
    }

    ofstream file(fileName.c_str(), ios::app);

    if (!file)
    {
      cout << "\nError opening raw materials file!\n";
      return false;
    }

    file << material.getMaterialID() << "|"
         << material.getMaterialName() << "|"
         << material.getQuantity() << "|"
         << material.getUnitPrice() << "|"
         << material.getUnit() << endl;

    file.close();

    if (!file)
    {
      cout << "\nError saving raw material!\n";
      return false;
    }

    cout << "\nRaw Material saved to file successfully!\n";
    return true;
  }

  // Display Saved Raw Materials
  void displaySavedMaterials()
  {
    ifstream file(fileName.c_str());

    if (!file)
    {
      cout << "\nRaw Materials file not found!\n";
      return;
    }

    string line;
    int count = 0;

    cout << "\n--- Saved Raw Materials ---\n";

    while (getline(file, line))
    {
      cout << line << endl;
      count++;
    }

    if (count == 0)
      cout << "No raw material records found!\n";

    file.close();
  }

  // Load Raw Materials into Linked List
  void loadMaterials(RawMaterialList &materialList)
  {
    ifstream file(fileName.c_str());

    if (!file)
    {
      cout << "\nRaw Materials file not found!\n";
      return;
    }

    string line;
    int loadedCount = 0;
    int skippedCount = 0;

    cout << "\n--- Loading Raw Materials ---\n";

    while (getline(file, line))
    {
      stringstream ss(line);

      string id, name, quantity, price, unit;

      getline(ss, id, '|');
      getline(ss, name, '|');
      getline(ss, quantity, '|');
      getline(ss, price, '|');
      getline(ss, unit);

      if (id.empty() || name.empty() ||
          quantity.empty() || price.empty() || unit.empty())
      {
        cout << "\nInvalid Record Skipped!\n";
        skippedCount++;
        continue;
      }

      double parsedID, parsedQuantity, parsedPrice;

      if (!parseNumber(id, parsedID) ||
          !parseNumber(quantity, parsedQuantity) ||
          !parseNumber(price, parsedPrice) ||
          parsedID <= 0 ||
          parsedID > 2147483647 ||
          parsedID != static_cast<int>(parsedID) ||
          parsedQuantity < 0 ||
          parsedPrice < 0)
      {
        cout << "\nInvalid Numeric Data! Record Skipped.\n";
        skippedCount++;
        continue;
      }

      int materialID = static_cast<int>(parsedID);

      RawMaterial material(
          materialID,
          name,
          parsedQuantity,
          parsedPrice,
          unit);

      if (materialList.insertMaterial(material))
      {
        loadedCount++;
      }
      else
      {
        skippedCount++;
      }
    }

    file.close();

    cout << "\nTotal Raw Materials Loaded: "
         << loadedCount << endl;

    cout << "Total Records Skipped: "
         << skippedCount << endl;
  }
};

#endif
