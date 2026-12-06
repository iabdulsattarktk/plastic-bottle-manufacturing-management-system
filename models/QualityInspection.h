
#ifndef QUALITYINSPECTION_H
#define QUALITYINSPECTION_H

#include <iostream>
#include <string>
using namespace std;

class QualityInspection
{
private:
  int inspectionID;
  int batchID;
  int bottlesChecked;
  int defectiveBottles;
  string inspectionDate;
  string result;

public:
  QualityInspection(int iID, int bID, int checked,
                    int defective, string date,
                    string inspectionResult)
  {
    inspectionID = iID;
    batchID = bID;

    bottlesChecked = (checked > 0) ? checked : 0;

    if (defective >= 0 && defective <= bottlesChecked)
      defectiveBottles = defective;
    else
      defectiveBottles = 0;

    inspectionDate = date;

    if (inspectionResult == "Approved" ||
        inspectionResult == "Rejected")
      result = inspectionResult;
    else
      result = "Rejected";
  }

  int getInspectionID() const
  {
    return inspectionID;
  }

  int getBatchID() const
  {
    return batchID;
  }

  int getBottlesChecked() const
  {
    return bottlesChecked;
  }

  int getDefectiveBottles() const
  {
    return defectiveBottles;
  }

  string getInspectionDate() const
  {
    return inspectionDate;
  }

  string getResult() const
  {
    return result;
  }

  void setBottlesChecked(int checked)
  {
    if (checked > 0 && defectiveBottles <= checked)
      bottlesChecked = checked;
  }

  void setDefectiveBottles(int defective)
  {
    if (defective >= 0 && defective <= bottlesChecked)
      defectiveBottles = defective;
  }

  void setInspectionDate(string date)
  {
    if (date != "")
      inspectionDate = date;
  }

  void setResult(string inspectionResult)
  {
    if (inspectionResult == "Approved" ||
        inspectionResult == "Rejected")
    {
      result = inspectionResult;
    }
  }

  void displayInspection() const
  {
    cout << "\n--- Quality Inspection Details ---" << endl;
    cout << "Inspection ID: " << inspectionID << endl;
    cout << "Batch ID: " << batchID << endl;
    cout << "Bottles Checked: " << bottlesChecked << endl;
    cout << "Defective Bottles: " << defectiveBottles << endl;
    cout << "Inspection Date: " << inspectionDate << endl;
    cout << "Result: " << result << endl;
  }
};

#endif
