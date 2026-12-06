
#ifndef SORTINGALGORITHMS_H
#define SORTINGALGORITHMS_H

#include <iostream>
#include <vector>
#include "../models/Products.h"

using namespace std;

class SortingAlgorithms
{
public:
  // =====================================
  // BUBBLE SORT
  // =====================================

  static void bubbleSort(Product products[], int size)
  {
    for (int i = 0; i < size - 1; i++)
    {
      for (int j = 0; j < size - i - 1; j++)
      {
        if (products[j].getProductID() >
            products[j + 1].getProductID())
        {
          Product temp = products[j];

          products[j] = products[j + 1];

          products[j + 1] = temp;
        }
      }
    }

    cout << "\nProducts sorted using Bubble Sort!\n";
  }

  // =====================================
  // MERGE SORT
  // =====================================

  static void merge(Product products[], int left,
                    int middle, int right)
  {
    vector<Product> temp;

    int i = left;
    int j = middle + 1;

    // Merge two sorted parts
    while (i <= middle && j <= right)
    {
      if (products[i].getProductID() <=
          products[j].getProductID())
      {
        temp.push_back(products[i]);
        i++;
      }
      else
      {
        temp.push_back(products[j]);
        j++;
      }
    }

    // Copy remaining left elements
    while (i <= middle)
    {
      temp.push_back(products[i]);
      i++;
    }

    // Copy remaining right elements
    while (j <= right)
    {
      temp.push_back(products[j]);
      j++;
    }

    // Copy sorted elements back
    for (int k = 0; k < (int)temp.size(); k++)
    {
      products[left + k] = temp[k];
    }
  }

  static void mergeSort(Product products[], int left, int right)
  {
    if (left < right)
    {
      int middle = left + (right - left) / 2;

      mergeSort(products, left, middle);

      mergeSort(products, middle + 1, right);

      merge(products, left, middle, right);
    }
  }

  // =====================================
  // DISPLAY SORTED PRODUCTS
  // =====================================

  static void displaySortedProducts(Product products[], int size)
  {
    for (int i = 0; i < size; i++)
    {
      products[i].displayProduct();
    }
  }
};

#endif
