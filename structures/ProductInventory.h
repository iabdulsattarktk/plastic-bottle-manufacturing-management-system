
#ifndef PRODUCTINVENTORY_H
#define PRODUCTINVENTORY_H

#include <iostream>
#include "../models/Products.h"

using namespace std;

// BST Node Structure
struct ProductNode
{
  Product data;
  ProductNode *left;
  ProductNode *right;

  ProductNode(const Product &product)
      : data(product), left(NULL), right(NULL)
  {
  }
};

// Binary Search Tree Class
class ProductInventory
{
private:
  ProductNode *root;

  // Insert Helper Function
  ProductNode *insertNode(
      ProductNode *current,
      const Product &product,
      bool &inserted)
  {
    if (current == NULL)
    {
      inserted = true;
      return new ProductNode(product);
    }

    if (product.getProductID() < current->data.getProductID())
    {
      current->left = insertNode(current->left, product, inserted);
    }
    else if (product.getProductID() > current->data.getProductID())
    {
      current->right = insertNode(current->right, product, inserted);
    }
    else
    {
      cout << "\nDuplicate Product ID! Cannot insert.\n";
    }

    return current;
  }

  // Search Helper Function
  ProductNode *searchNode(ProductNode *current, int id)
  {
    if (current == NULL || current->data.getProductID() == id)
    {
      return current;
    }

    if (id < current->data.getProductID())
    {
      return searchNode(current->left, id);
    }

    return searchNode(current->right, id);
  }

  // Delete Minimum Node
  ProductNode *deleteMinNode(ProductNode *current)
  {
    if (current->left == NULL)
    {
      ProductNode *rightChild = current->right;
      delete current;
      return rightChild;
    }

    current->left = deleteMinNode(current->left);
    return current;
  }

  // Delete Helper Function
  ProductNode *deleteNode(
      ProductNode *current,
      int id,
      Product &deletedProduct,
      bool &found)
  {
    if (current == NULL)
    {
      return NULL;
    }

    if (id < current->data.getProductID())
    {
      current->left = deleteNode(
          current->left, id, deletedProduct, found);
    }
    else if (id > current->data.getProductID())
    {
      current->right = deleteNode(
          current->right, id, deletedProduct, found);
    }
    else
    {
      found = true;
      deletedProduct = current->data;

      // Case 1: No Child
      if (current->left == NULL && current->right == NULL)
      {
        delete current;
        return NULL;
      }

      // Case 2: One Child
      if (current->left == NULL)
      {
        ProductNode *temp = current->right;
        delete current;
        return temp;
      }

      if (current->right == NULL)
      {
        ProductNode *temp = current->left;
        delete current;
        return temp;
      }

      // Case 3: Two Children
      ProductNode *successor = current->right;

      while (successor->left != NULL)
      {
        successor = successor->left;
      }

      current->data = successor->data;
      current->right = deleteMinNode(current->right);
    }

    return current;
  }

  // Inorder Traversal
  void inorderTraversal(ProductNode *current)
  {
    if (current == NULL)
    {
      return;
    }

    inorderTraversal(current->left);
    current->data.displayProduct();
    inorderTraversal(current->right);
  }

  // Count Nodes
  int countNodes(ProductNode *current)
  {
    if (current == NULL)
    {
      return 0;
    }

    return 1 + countNodes(current->left) +
           countNodes(current->right);
  }

  // Destroy Tree
  void destroyTree(ProductNode *current)
  {
    if (current == NULL)
    {
      return;
    }

    destroyTree(current->left);
    destroyTree(current->right);

    delete current;
  }

public:
  // Constructor
  ProductInventory()
  {
    root = NULL;
  }

  // Check Whether Product Exists
  bool containsProduct(int id)
  {
    if (id <= 0)
    {
      return false;
    }

    return searchNode(root, id) != NULL;
  }

  // Insert Product
  bool insertProduct(const Product &product)
  {
    if (product.getProductID() <= 0)
    {
      cout << "\nInvalid Product ID!\n";
      return false;
    }

    bool inserted = false;

    root = insertNode(root, product, inserted);

    if (inserted)
    {
      cout << "\nProduct inserted successfully!\n";
    }

    return inserted;
  }

  // Search Product
  void searchProduct(int id)
  {
    if (id <= 0)
    {
      cout << "\nInvalid Product ID!\n";
      return;
    }

    ProductNode *result = searchNode(root, id);

    if (result == NULL)
    {
      cout << "\nProduct not found!\n";
    }
    else
    {
      cout << "\nProduct Found!\n";
      result->data.displayProduct();
    }
  }

  // Delete Product
  bool deleteProduct(int id, Product &deletedProduct)
  {
    if (id <= 0)
    {
      cout << "\nInvalid Product ID!\n";
      return false;
    }

    bool found = false;

    root = deleteNode(root, id, deletedProduct, found);

    if (found)
    {
      cout << "\nProduct deleted successfully!\n";
    }
    else
    {
      cout << "\nProduct not found! Cannot delete.\n";
    }

    return found;
  }

  // Display Products in Sorted Order
  void displayProducts()
  {
    if (root == NULL)
    {
      cout << "\nProduct Inventory is empty!\n";
      return;
    }

    cout << "\n--- Products (Sorted by Product ID) ---\n";
    inorderTraversal(root);
  }

  // Count Products
  int countProducts()
  {
    return countNodes(root);
  }

  // Destructor
  ~ProductInventory()
  {
    destroyTree(root);
    root = NULL;
  }
};

#endif
