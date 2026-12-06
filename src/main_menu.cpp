#include <iostream>
#include <string>
#include <limits>

#include "../models/Products.h"
#include "../models/Customer.h"
#include "../models/RawMaterial.h"
#include "../models/ProductionBatch.h"
#include "../models/QualityInspection.h"
#include "../models/CustomerOrder.h"

#include "../structures/ProductInventory.h"
#include "../structures/CustomerHashTable.h"
#include "../structures/RawMaterialList.h"
#include "../structures/ProductionList.h"
#include "../structures/QualityInspectionList.h"
#include "../structures/OrderQueue.h"
#include "../structures/UndoStack.h"
#include "../structures/SortingAlgorithms.h"

#include "../modules/ProductFile.h"
#include "../modules/CustomerFile.h"
#include "../modules/RawMaterialFile.h"
#include "../modules/ProductionFile.h"
#include "../modules/QualityInspectionFile.h"
#include "../modules/CustomerOrderFile.h"

using namespace std;

// =====================================================
// GLOBAL DATA STRUCTURES AND FILE HANDLERS
// =====================================================

ProductInventory inventory;
CustomerHashTable customers;
RawMaterialList rawMaterials;
ProductionList productionBatches;
QualityInspectionList inspections;
OrderQueue orders;
UndoStack undoStack;

ProductFile productFile;
CustomerFile customerFile;
RawMaterialFile rawMaterialFile;
ProductionFile productionFile;

// =====================================================
// INPUT HELPERS
// =====================================================

int readInt(string prompt)
{
  int value;

  while (true)
  {
    cout << prompt;

    if (cin >> value)
    {
      cin.ignore(numeric_limits<streamsize>::max(), '\n');
      return value;
    }

    cout << "Invalid input! Please enter a whole number.\n";
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
  }
}

double readDouble(string prompt)
{
  double value;

  while (true)
  {
    cout << prompt;

    if (cin >> value)
    {
      cin.ignore(numeric_limits<streamsize>::max(), '\n');
      return value;
    }

    cout << "Invalid input! Please enter a numeric value.\n";
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
  }
}

string readText(string prompt)
{
  string value;

  do
  {
    cout << prompt;
    getline(cin, value);

    if (value.empty())
      cout << "This field cannot be empty.\n";

    if (value.find('|') != string::npos)
    {
      cout << "The | character is not allowed. Please enter again.\n";
      value = "";
    }
  } while (value.empty());

  return value;
}

void loadAllData()
{
  cout << "\nLoading saved project data...\n";

  productFile.loadProducts(inventory);
  customerFile.loadCustomers(customers);
  rawMaterialFile.loadMaterials(rawMaterials);
  productionFile.loadBatches(productionBatches);
  loadInspections(inspections);
  loadOrders(orders);

  cout << "\nData loading completed.\n";
}

// =====================================================
// PRODUCT MANAGEMENT
// =====================================================

void addProduct()
{
  cout << "\n--- Add New Product ---\n";

  int id = readInt("Product ID: ");
  string name = readText("Product Name: ");
  int capacity = readInt("Bottle Capacity (ml): ");
  double price = readDouble("Unit Price: ");
  int stock = readInt("Stock Quantity: ");

  if (id <= 0 || capacity <= 0 || price < 0 || stock < 0)
  {
    cout << "\nInvalid product values. Product was not added.\n";
    return;
  }

  Product product(id, name, capacity, price, stock);

  if (inventory.insertProduct(product))
  {
    productFile.saveProduct(product);
    undoStack.push(ADD_PRODUCT, product);
  }
}

void searchProduct()
{
  int id = readInt("Enter Product ID to search: ");
  inventory.searchProduct(id);
}

void deleteProduct()
{
  int id = readInt("Enter Product ID to delete: ");
  Product deleted(0, "Temporary", 0, 0.0, 0);

  if (inventory.deleteProduct(id, deleted))
  {
    undoStack.push(DELETE_PRODUCT, deleted);
    if (productFile.deleteProduct(id))
      cout << "\nProduct deleted from saved file successfully!\n";
  }

}

void productMenu()
{
  int choice;

  do
  {
    cout << "\n========== PRODUCT MANAGEMENT ==========\n";
    cout << "1. Add Product\n";
    cout << "2. Search Product\n";
    cout << "3. Delete Product\n";
    cout << "4. Display All Products\n";
    cout << "5. Display Saved Product File\n";
    cout << "6. Product Count\n";
    cout << "0. Back to Main Menu\n";

    choice = readInt("Enter choice: ");

    switch (choice)
    {
    case 1:
      addProduct();
      break;
    case 2:
      searchProduct();
      break;
    case 3:
      deleteProduct();
      break;
    case 4:
      inventory.displayProducts();
      break;
    case 5:
      productFile.displaySavedProducts();
      break;
    case 6:
      cout << "Total Products: " << inventory.countProducts() << endl;
      break;
    case 0:
      break;
    default:
      cout << "Invalid choice!\n";
    }
  } while (choice != 0);
}

// =====================================================
// CUSTOMER MANAGEMENT
// =====================================================

void addCustomer()
{
  cout << "\n--- Add New Customer ---\n";

  int id = readInt("Customer ID: ");
  string company = readText("Company Name: ");
  string contact = readText("Contact Person: ");
  string phone = readText("Phone Number: ");
  string address = readText("Address: ");

  if (id <= 0)
  {
    cout << "Customer ID must be positive.\n";
    return;
  }

  Customer customer(id, company, contact, phone, address);

  if (customers.insertCustomer(customer))
    customerFile.saveCustomer(customer);
}

void customerMenu()
{
  int choice;

  do
  {
    cout << "\n========== CUSTOMER MANAGEMENT ==========\n";
    cout << "1. Add Customer\n";
    cout << "2. Search Customer\n";
    cout << "3. Display All Customers\n";
    cout << "4. Customer Count\n";
    cout << "5. Display Saved Customer File\n";
    cout << "0. Back to Main Menu\n";

    choice = readInt("Enter choice: ");

    switch (choice)
    {
    case 1:
      addCustomer();
      break;
    case 2:
      customers.searchCustomer(readInt("Enter Customer ID: "));
      break;
    case 3:
      customers.displayCustomers();
      break;
    case 4:
      cout << "Total Customers: " << customers.countCustomers() << endl;
      break;
    case 5:
      customerFile.displaySavedCustomers();
      break;
    case 0:
      break;
    default:
      cout << "Invalid choice!\n";
    }
  } while (choice != 0);
}

// =====================================================
// RAW MATERIAL MANAGEMENT
// =====================================================

void addRawMaterial()
{
  cout << "\n--- Add Raw Material ---\n";

  int id = readInt("Material ID: ");
  string name = readText("Material Name: ");
  double quantity = readDouble("Quantity: ");
  double price = readDouble("Unit Price: ");
  string unit = readText("Measurement Unit (KG, Litre etc.): ");

  if (id <= 0 || quantity < 0 || price < 0)
  {
    cout << "Invalid raw material values.\n";
    return;
  }

  RawMaterial material(id, name, quantity, price, unit);

  if (rawMaterials.insertMaterial(material))
    rawMaterialFile.saveMaterial(material);
}

void rawMaterialMenu()
{
  int choice;

  do
  {
    cout << "\n========== RAW MATERIAL MANAGEMENT ==========\n";
    cout << "1. Add Raw Material\n";
    cout << "2. Search Raw Material\n";
    cout << "3. Delete Raw Material\n";
    cout << "4. Display All Raw Materials\n";
    cout << "5. Display Saved Raw Material File\n";
    cout << "6. Raw Material Count\n";
    cout << "0. Back to Main Menu\n";

    choice = readInt("Enter choice: ");

    switch (choice)
    {
    case 1:
      addRawMaterial();
      break;
    case 2:
      rawMaterials.searchMaterial(readInt("Enter Material ID: "));
      break;
    case 3:
    {
      int id = readInt("Enter Material ID to delete: ");
      if (rawMaterials.deleteMaterial(id) &&
          rawMaterialFile.deleteMaterial(id))
        cout << "Raw material deleted successfully!\n";
      break;
    }
    case 4:
      rawMaterials.displayList();
      break;
    case 5:
      rawMaterialFile.displaySavedMaterials();
      break;
    case 6:
      cout << "Total Raw Materials: " << rawMaterials.countMaterials() << endl;
      break;
    case 0:
      break;
    default:
      cout << "Invalid choice!\n";
    }
  } while (choice != 0);
}

// =====================================================
// PRODUCTION MANAGEMENT
// =====================================================

void addProductionBatch()
{
  cout << "\n--- Add Production Batch ---\n";

  int batchID = readInt("Batch ID: ");
  int productID = readInt("Product ID: ");
  int quantity = readInt("Produced Quantity: ");
  string date = readText("Production Date (YYYY-MM-DD): ");

  cout << "Status options: Pending / Approved / Rejected\n";
  string status = readText("Batch Status: ");

  if (batchID <= 0 || productID <= 0 || quantity <= 0 ||
      (status != "Pending" && status != "Approved" && status != "Rejected"))
  {
    cout << "Invalid production batch values.\n";
    return;
  }

  ProductionBatch batch(batchID, productID, quantity, date, status);

  if (productionBatches.insertAtEnd(batch))
    productionFile.saveBatch(batch);
}

void productionMenu()
{
  int choice;

  do
  {
    cout << "\n========== PRODUCTION MANAGEMENT ==========\n";
    cout << "1. Add Production Batch\n";
    cout << "2. Search Production Batch\n";
    cout << "3. Delete Production Batch\n";
    cout << "4. Display All Production Batches\n";
    cout << "5. Display Saved Production File\n";
    cout << "6. Production Batch Count\n";
    cout << "0. Back to Main Menu\n";

    choice = readInt("Enter choice: ");

    switch (choice)
    {
    case 1:
      addProductionBatch();
      break;
    case 2:
      productionBatches.searchBatch(readInt("Enter Batch ID: "));
      break;
    case 3:
    {
      int id = readInt("Enter Batch ID to delete: ");
      if (productionBatches.deleteBatch(id) &&
          productionFile.deleteBatch(id))
        cout << "Production batch deleted successfully!\n";
      break;
    }
    case 4:
      productionBatches.displayList();
      break;
    case 5:
      productionFile.displaySavedBatches();
      break;
    case 6:
      cout << "Total Production Batches: " << productionBatches.countBatches() << endl;
      break;
    case 0:
      break;
    default:
      cout << "Invalid choice!\n";
    }
  } while (choice != 0);
}

// =====================================================
// QUALITY INSPECTION MANAGEMENT
// =====================================================

void addInspection()
{
  cout << "\n--- Add Quality Inspection ---\n";

  int inspectionID = readInt("Inspection ID: ");
  int batchID = readInt("Batch ID: ");
  int checked = readInt("Bottles Checked: ");
  int defective = readInt("Defective Bottles: ");
  string date = readText("Inspection Date (YYYY-MM-DD): ");

  cout << "Result options: Approved / Rejected\n";
  string result = readText("Inspection Result: ");

  if (inspectionID <= 0 || batchID <= 0 || checked <= 0 ||
      defective < 0 || defective > checked ||
      (result != "Approved" && result != "Rejected"))
  {
    cout << "Invalid inspection values.\n";
    return;
  }

  QualityInspection inspection(
      inspectionID, batchID, checked, defective, date, result);

  if (saveInspection(inspection))
    inspections.insertInspection(inspection);
}

void qualityInspectionMenu()
{
  int choice;

  do
  {
    cout << "\n========== QUALITY INSPECTION ==========\n";
    cout << "1. Add Inspection\n";
    cout << "2. Search Inspection\n";
    cout << "3. Delete Inspection\n";
    cout << "4. Display All Inspections\n";
    cout << "5. Display Saved Inspection File\n";
    cout << "6. Inspection Count\n";
    cout << "0. Back to Main Menu\n";

    choice = readInt("Enter choice: ");

    switch (choice)
    {
    case 1:
      addInspection();
      break;
    case 2:
    {
      int id = readInt("Enter Inspection ID: ");
      if (inspections.searchInspection(id))
        cout << "Inspection found.\n";
      else
        cout << "Inspection not found.\n";
      break;
    }
    case 3:
    {
      int id = readInt("Enter Inspection ID to delete: ");
      if (inspections.deleteInspection(id) &&
          deleteInspectionFromFile(id))
        cout << "Inspection deleted from current session.\n";
      else
        cout << "Inspection not found.\n";
      cout << "Note: saved file is not rewritten by this operation.\n";
      break;
    }
    case 4:
      inspections.displayList();
      break;
    case 5:
      displaySavedInspections();
      break;
    case 6:
      cout << "Total Inspections: " << inspections.countInspections() << endl;
      break;
    case 0:
      break;
    default:
      cout << "Invalid choice!\n";
    }
  } while (choice != 0);
}

// =====================================================
// CUSTOMER ORDER MANAGEMENT
// =====================================================

void addCustomerOrder()
{
  cout << "\n--- Create Customer Order ---\n";

  int orderID = readInt("Order ID: ");
  int customerID = readInt("Customer ID: ");
  int productID = readInt("Product ID: ");
  int quantity = readInt("Order Quantity: ");
  string date = readText("Order Date (YYYY-MM-DD): ");

  // Validate basic input
  if (orderID <= 0 || customerID <= 0 ||
      productID <= 0 || quantity <= 0)
  {
    cout << "\nInvalid order values. Order was not created.\n";
    return;
  }

  // Check whether customer exists
  if (!customers.containsCustomer(customerID))
  {
    cout << "\nCustomer ID does not exist!\n";
    cout << "Please register the customer first.\n";
    return;
  }

  // Check whether product exists
  if (!inventory.containsProduct(productID))
  {
    cout << "\nProduct ID does not exist!\n";
    cout << "Please add the product first.\n";
    return;
  }

  // Check duplicate Order ID in current queue
  if (orders.searchOrder(orderID))
  {
    cout << "\nOrder ID already exists in the queue!\n";
    return;
  }

  CustomerOrder order(
      orderID,
      customerID,
      productID,
      quantity,
      date,
      "Pending");

  // Save order and then insert into queue
  if (saveOrder(order))
  {
    if (orders.enqueue(order))
    {
      cout << "\nOrder created successfully!\n";
    }
    else
    {
      cout << "\nOrder was saved but could not be added to queue.\n";
    }
  }
}

void orderMenu()
{
  int choice;

  do
  {
    cout << "\n========== CUSTOMER ORDER MANAGEMENT ==========\n";
    cout << "1. Create Customer Order\n";
    cout << "2. View Next Order\n";
    cout << "3. Process Next Order (Dequeue)\n";
    cout << "4. Display Order Queue\n";
    cout << "5. Search Order\n";
    cout << "6. Order Count\n";
    cout << "7. Display Saved Orders File\n";
    cout << "0. Back to Main Menu\n";

    choice = readInt("Enter choice: ");

    switch (choice)
    {
    case 1:
      addCustomerOrder();
      break;
    case 2:
      orders.peek();
      break;
    case 3:
      if (orders.countOrders() > 0)
      {
        orders.dequeue();
        deleteFirstOrderFromFile();
      }
      else
      {
        orders.dequeue();
      }
      break;
    case 4:
      orders.displayQueue();
      break;
    case 5:
    {
      int id = readInt("Enter Order ID: ");
      if (orders.searchOrder(id))
        cout << "Order found in queue.\n";
      else
        cout << "Order not found in queue.\n";
      break;
    }
    case 6:
      cout << "Orders in Queue: " << orders.countOrders() << endl;
      break;
    case 7:
      displaySavedOrders();
      break;
    case 0:
      break;
    default:
      cout << "Invalid choice!\n";
    }
  } while (choice != 0);
}

// =====================================================
// SORTING AND UNDO
// =====================================================

void sortingMenu()
{
  cout << "\n========== SORTING ALGORITHMS ==========\n";
  cout << "This demonstration sorts a sample product array by Product ID.\n";
  cout << "It does not modify the live BST inventory.\n";

  Product products[] =
      {
          Product(50, "Bottle A", 500, 10.0, 100),
          Product(30, "Bottle B", 250, 8.0, 200),
          Product(70, "Bottle C", 1000, 15.0, 150),
          Product(20, "Bottle D", 100, 5.0, 300),
          Product(40, "Bottle E", 750, 12.0, 120)};

  int size = sizeof(products) / sizeof(products[0]);

  cout << "\n1. Bubble Sort\n";
  cout << "2. Merge Sort\n";
  int choice = readInt("Choose sorting algorithm: ");

  if (choice == 1)
    SortingAlgorithms::bubbleSort(products, size);
  else if (choice == 2)
    SortingAlgorithms::mergeSort(products, 0, size - 1);
  else
  {
    cout << "Invalid choice!\n";
    return;
  }

  SortingAlgorithms::displaySortedProducts(products, size);
}

void undoMenu()
{
  cout << "\n========== UNDO PRODUCT OPERATION ==========\n";
  cout << "1. Undo Latest Product Operation\n";
  cout << "2. View Undo Stack\n";
  cout << "3. View Latest Operation\n";

  int choice = readInt("Enter choice: ");

  switch (choice)
  {
  case 1:
    undoStack.undo(inventory);
    cout << "Note: undo currently affects the running BST only, not the saved file.\n";
    break;
  case 2:
    undoStack.displayStack();
    break;
  case 3:
    undoStack.peek();
    break;
  default:
    cout << "Invalid choice!\n";
  }
}

// =====================================================
// MAIN MENU
// =====================================================

int main()
{
  loadAllData();

  int choice;

  do
  {
    cout << "\n";
    cout << "============================================\n";
    cout << " PLASTIC BOTTLE MANUFACTURING MANAGEMENT\n";
    cout << "                 SYSTEM\n";
    cout << "============================================\n";
    cout << "1. Product Management (BST)\n";
    cout << "2. Customer Management (Hash Table)\n";
    cout << "3. Raw Material Management (Linked List)\n";
    cout << "4. Production Management (Linked List)\n";
    cout << "5. Quality Inspection Management (Linked List)\n";
    cout << "6. Customer Order Management (Queue)\n";
    cout << "7. Sorting Algorithms\n";
    cout << "8. Undo Product Operation (Stack)\n";
    cout << "0. Exit\n";
    cout << "============================================\n";

    choice = readInt("Enter your choice: ");

    switch (choice)
    {
    case 1:
      productMenu();
      break;
    case 2:
      customerMenu();
      break;
    case 3:
      rawMaterialMenu();
      break;
    case 4:
      productionMenu();
      break;
    case 5:
      qualityInspectionMenu();
      break;
    case 6:
      orderMenu();
      break;
    case 7:
      sortingMenu();
      break;
    case 8:
      undoMenu();
      break;
    case 0:
      cout << "\nThank you for using PBMMS. Goodbye!\n";
      break;
    default:
      cout << "\nInvalid menu choice. Please try again.\n";
    }

  } while (choice != 0);

  return 0;
}
