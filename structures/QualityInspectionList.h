
#ifndef QUALITYINSPECTIONLIST_H
#define QUALITYINSPECTIONLIST_H

#include <iostream>
#include "../models/QualityInspection.h"
using namespace std;

struct QualityInspectionNode
{
  QualityInspection data;
  QualityInspectionNode *next;

  QualityInspectionNode(const QualityInspection &inspection)
      : data(inspection), next(NULL)
  {
  }
};

class QualityInspectionList
{
private:
  QualityInspectionNode *head;

public:
  QualityInspectionList()
  {
    head = NULL;
  }

  bool insertInspection(const QualityInspection &inspection)
  {
    if (searchInspection(inspection.getInspectionID()))
      return false;

    QualityInspectionNode *newNode =
        new QualityInspectionNode(inspection);

    if (head == NULL)
    {
      head = newNode;
      return true;
    }

    QualityInspectionNode *temp = head;

    while (temp->next != NULL)
      temp = temp->next;

    temp->next = newNode;
    return true;
  }

  bool searchInspection(int id) const
  {
    QualityInspectionNode *temp = head;

    while (temp != NULL)
    {
      if (temp->data.getInspectionID() == id)
        return true;

      temp = temp->next;
    }

    return false;
  }

  bool deleteInspection(int id)
  {
    if (head == NULL)
      return false;

    if (head->data.getInspectionID() == id)
    {
      QualityInspectionNode *temp = head;
      head = head->next;
      delete temp;
      return true;
    }

    QualityInspectionNode *current = head;

    while (current->next != NULL)
    {
      if (current->next->data.getInspectionID() == id)
      {
        QualityInspectionNode *temp = current->next;
        current->next = temp->next;
        delete temp;
        return true;
      }

      current = current->next;
    }

    return false;
  }

  void displayList() const
  {
    if (head == NULL)
    {
      cout << "\nNo Quality Inspections Found!" << endl;
      return;
    }

    QualityInspectionNode *temp = head;

    while (temp != NULL)
    {
      temp->data.displayInspection();
      temp = temp->next;
    }
  }

  int countInspections() const
  {
    int count = 0;
    QualityInspectionNode *temp = head;

    while (temp != NULL)
    {
      count++;
      temp = temp->next;
    }

    return count;
  }

  ~QualityInspectionList()
  {
    QualityInspectionNode *temp;

    while (head != NULL)
    {
      temp = head;
      head = head->next;
      delete temp;
    }
  }
};

#endif
