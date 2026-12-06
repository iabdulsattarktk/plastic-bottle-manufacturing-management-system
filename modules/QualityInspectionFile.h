
#ifndef QUALITYINSPECTIONFILE_H
#define QUALITYINSPECTIONFILE_H

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include "../models/QualityInspection.h"
#include "../structures/QualityInspectionList.h"
using namespace std;

const string QUALITY_INSPECTION_FILE =
    "../data/qualityinspections.txt";

inline bool isValidInspectionInteger(const string &value, int &number)
{
  stringstream ss(value);
  char extra;

  if (!(ss >> number))
    return false;

  if (ss >> extra)
    return false;

  return true;
}

inline bool inspectionIDExistsInFile(int id)
{
  ifstream file(QUALITY_INSPECTION_FILE.c_str());
  string line;

  while (getline(file, line))
  {
    stringstream ss(line);
    string field;

    if (getline(ss, field, '|'))
    {
      int existingID;

      if (isValidInspectionInteger(field, existingID) &&
          existingID == id)
      {
        return true;
      }
    }
  }

  return false;
}

inline bool saveInspection(const QualityInspection &inspection)
{
  if (inspection.getInspectionID() <= 0 ||
      inspection.getBatchID() <= 0 ||
      inspection.getBottlesChecked() <= 0 ||
      inspection.getDefectiveBottles() < 0 ||
      inspection.getDefectiveBottles() >
          inspection.getBottlesChecked() ||
      inspection.getInspectionDate().empty() ||
      (inspection.getResult() != "Approved" &&
       inspection.getResult() != "Rejected"))
  {
    cout << "\nInvalid Quality Inspection Record!" << endl;
    return false;
  }

  if (inspectionIDExistsInFile(inspection.getInspectionID()))
  {
    cout << "\nInspection ID Already Exists!" << endl;
    return false;
  }

  ofstream file(QUALITY_INSPECTION_FILE.c_str(), ios::app);

  if (!file)
  {
    cout << "\nUnable to Open Quality Inspection File!" << endl;
    return false;
  }

  file << inspection.getInspectionID() << "|"
       << inspection.getBatchID() << "|"
       << inspection.getBottlesChecked() << "|"
       << inspection.getDefectiveBottles() << "|"
       << inspection.getInspectionDate() << "|"
       << inspection.getResult() << endl;

  if (!file)
  {
    cout << "\nError Saving Quality Inspection!" << endl;
    return false;
  }

  file.close();

  cout << "\nQuality Inspection Saved Successfully!" << endl;
  return true;
}

inline bool deleteInspectionFromFile(int id)
{
  ifstream input(QUALITY_INSPECTION_FILE.c_str());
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
    if (isValidInspectionInteger(savedID, existingID) &&
        existingID == id)
      deleted = true;
    else
      keptRecords += line + "\n";
  }
  input.close();

  if (!deleted)
    return false;

  ofstream output(QUALITY_INSPECTION_FILE.c_str(), ios::trunc);
  if (!output)
    return false;

  output << keptRecords;
  output.close();
  return true;
}

inline void displaySavedInspections()
{
  ifstream file(QUALITY_INSPECTION_FILE.c_str());

  if (!file)
  {
    cout << "\nNo Quality Inspection File Found!" << endl;
    return;
  }

  string line;
  bool found = false;

  cout << "\n--- Saved Quality Inspections ---" << endl;

  while (getline(file, line))
  {
    stringstream ss(line);
    string id, batchID, checked, defective, date, result;
    string extra;

    if (getline(ss, id, '|') &&
        getline(ss, batchID, '|') &&
        getline(ss, checked, '|') &&
        getline(ss, defective, '|') &&
        getline(ss, date, '|') &&
        getline(ss, result, '|') &&
        !(ss >> extra))
    {
      int iID, bID, bottles, defects;

      if (isValidInspectionInteger(id, iID) &&
          isValidInspectionInteger(batchID, bID) &&
          isValidInspectionInteger(checked, bottles) &&
          isValidInspectionInteger(defective, defects) &&
          iID > 0 && bID > 0 && bottles > 0 &&
          defects >= 0 && defects <= bottles &&
          !date.empty() &&
          (result == "Approved" || result == "Rejected"))
      {
        QualityInspection inspection(
            iID, bID, bottles, defects, date, result);

        inspection.displayInspection();
        found = true;
      }
    }
  }

  if (!found)
    cout << "\nNo Valid Records Found!" << endl;

  file.close();
}

inline void loadInspections(QualityInspectionList &list)
{
  ifstream file(QUALITY_INSPECTION_FILE.c_str());

  if (!file)
  {
    cout << "\nNo Quality Inspection File Found!" << endl;
    return;
  }

  string line;
  int loaded = 0;
  int skipped = 0;

  while (getline(file, line))
  {
    stringstream ss(line);
    string id, batchID, checked, defective, date, result;
    string extra;

    if (!(getline(ss, id, '|') &&
          getline(ss, batchID, '|') &&
          getline(ss, checked, '|') &&
          getline(ss, defective, '|') &&
          getline(ss, date, '|') &&
          getline(ss, result, '|')) ||
        (ss >> extra))
    {
      skipped++;
      continue;
    }

    int iID, bID, bottles, defects;

    if (!isValidInspectionInteger(id, iID) ||
        !isValidInspectionInteger(batchID, bID) ||
        !isValidInspectionInteger(checked, bottles) ||
        !isValidInspectionInteger(defective, defects) ||
        iID <= 0 || bID <= 0 || bottles <= 0 ||
        defects < 0 || defects > bottles ||
        date.empty() ||
        (result != "Approved" && result != "Rejected"))
    {
      skipped++;
      continue;
    }

    QualityInspection inspection(
        iID, bID, bottles, defects, date, result);

    if (list.insertInspection(inspection))
      loaded++;
    else
      skipped++;
  }

  file.close();

  cout << "\nQuality Inspection Loading Complete!" << endl;
  cout << "Successfully Loaded: " << loaded << endl;
  cout << "Skipped Records: " << skipped << endl;
}

#endif
