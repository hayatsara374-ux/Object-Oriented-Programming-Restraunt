#pragma once
#include <iostream>
#include <Windows.h> // add this llibrary to use clear screen function
#include <sstream>  // string stream for strings and file handling
#include <string>
#include "Vegetarian.h"
#include "Vegan.h"
#include "GlutenFree.h"
#include "speciality.h"
#include "drinks.h"
#include "Global.h"

using namespace std;

class Order {
private:
    static const int maxOrderItems = 100; 
    string itemNames[maxOrderItems];      // array to store item names for order
    int itemQuantities[maxOrderItems];    // array to store item quantities
    double itemPrices[maxOrderItems];    //array to store item prices
    int itemCount;   // to count item
    double totalPrice;  //total price for receipt
    bool paymentStatus; // for payment done or not
    static int orderCounter;  // to save order record

    static double totalSales; // get total sales
    static int totalOrders; // get total number of orders
    static string orderedItems[maxOrderItems]; // get item names
    static int itemOrderCount[maxOrderItems]; // get the number of times each item is ordered

    // create objects for every category
    Vegetarian vegetarianMenu;
    Vegan veganMenu;
    Gluten glutenFreeMenu;
    speciality specialtyMenu;
    drinks drinksMenu;

public:
    Order() : itemCount(0), totalPrice(0.0), paymentStatus(false) {}

    // function to add item to order for Vegetarian
    bool orderItem(Vegetarian& category, const string& itemName, int quantity) {
        for (int i = 0; i < category.getItemCount(); i++) {
            if (category.getItems()[i].getName() == itemName) {
                if (quantity > category.getItems()[i].getQuantity()) {
                    cout << "Not enough stock available!" << endl; // show error if order quantity is more than available quantity
                    return false;
                }
                else if (itemCount < maxOrderItems) {
                    itemNames[itemCount] = itemName;
                    itemQuantities[itemCount] = quantity;
                    itemPrices[itemCount] = category.getItems()[i].getPrice();
                    totalPrice += category.getItems()[i].getPrice() * quantity;
                    itemCount++;
                    cout << "Item added to order." << endl;
                    return true;
                }
                else {
                    cout << "error" << endl;
                    return false;
                }
            }
        }
        return false;
    }

    // function to add item to order for Vegan
    bool orderItem(Vegan& category, const string& itemName, int quantity) {
        for (int i = 0; i < category.getItemCount(); i++) {
            if (category.getItems()[i].getName() == itemName) {
                if (quantity > category.getItems()[i].getQuantity()) {
                    cout << "Not enough stock available!" << endl;
                    return false;
                }
                else if (itemCount < maxOrderItems) {
                    itemNames[itemCount] = itemName;
                    itemQuantities[itemCount] = quantity;
                    itemPrices[itemCount] = category.getItems()[i].getPrice();
                    totalPrice += category.getItems()[i].getPrice() * quantity;
                    itemCount++;
                    cout << "Item added to order." << endl;
                    return true;
                }
                else {
                    cout << "error" << endl;
                    return false;
                }
            }
        }
        return false;
    }

    // function to add item to order for Gluten-Free
    bool orderItem(Gluten& category, const string& itemName, int quantity) {
        for (int i = 0; i < category.getItemCount(); i++) {
            if (category.getItems()[i].getName() == itemName) {
                if (quantity > category.getItems()[i].getQuantity()) {
                    cout << "Not enough stock available!" << endl;
                    return false;
                }
                else if (itemCount < maxOrderItems) {
                    itemNames[itemCount] = itemName;
                    itemQuantities[itemCount] = quantity;
                    itemPrices[itemCount] = category.getItems()[i].getPrice();
                    totalPrice += category.getItems()[i].getPrice() * quantity;
                    itemCount++;
                    cout << "Item added to order." << endl;
                    return true;
                }
                else {
                    cout << "error" << endl;
                    return false;
                }
            }
        }
        return false;
    }

    // function to add item to order for Specialty
    bool orderItem(speciality& category, const string& itemName, int quantity) {
        for (int i = 0; i < category.getItemCount(); i++) {
            if (category.getItems()[i].getName() == itemName) {
                if (quantity > category.getItems()[i].getQuantity()) {
                    cout << "Not enough stock available!" << endl;
                    return false;
                }
                else if (itemCount < maxOrderItems) {
                    itemNames[itemCount] = itemName;
                    itemQuantities[itemCount] = quantity;
                    itemPrices[itemCount] = category.getItems()[i].getPrice();
                    totalPrice += category.getItems()[i].getPrice() * quantity;
                    itemCount++;
                    cout << "Item added to order." << endl;
                    return true;
                }
                else {
                    cout << "error" << endl;
                    return false;
                }
            }
        }
        return false;
    }

    // function to add item to order for drinks
    bool orderItem(drinks& category, const string& itemName, int quantity) {
        for (int i = 0; i < category.getItemCount(); i++) {
            if (category.getItems()[i].getName() == itemName) {
                if (quantity > category.getItems()[i].getQuantity()) {
                    cout << "Not enough stock available!" << endl;
                    return false;
                }
                else if (itemCount < maxOrderItems) {
                    itemNames[itemCount] = itemName;
                    itemQuantities[itemCount] = quantity;
                    itemPrices[itemCount] = category.getItems()[i].getPrice();
                    totalPrice += category.getItems()[i].getPrice() * quantity;
                    itemCount++;
                    cout << "Item added to order." << endl;
                    return true;
                }
                else {
                    cout << "error" << endl;
                    return false;
                }
            }
        }
        return false;
    }

    //function to update stock for inventory management
    void updateStock(const string& filename, const string& itemName, int quantity) {
        ifstream infile(filename);
        ofstream tempfile("temp.txt");  // open a temporary file to write updated data

        if (!infile || !tempfile) {
            cerr << "Error opening file!" << endl;
            return;
        }

        int sindex;
        string sitemName;
        double sprice;
        int squantity;

        bool itemFound = false;
        int updatedIndex = 1;  // start from index 1 for the updated list

        while (infile >> sindex >> ws && getline(infile, sitemName, ',') && infile >> sprice >> squantity) {
            // If item matches, update quantity
            if (sitemName == itemName) {
                squantity -= quantity;  // subtract ordered quantity from available quantity
                itemFound = true;

                // if stock is 0, we skip writing this item to the temporary file
                if (squantity == 0) {
                    cout << "Item " << sitemName << " is now discontinued due to stock running out." << endl;
                    continue;  // skip this item for save to the temporary file
                }

                // update ordered quanity from available quantity
                cout << "Quantity Updated for " << sitemName << endl;
            }

            // write the updated item to the file
            tempfile << updatedIndex << " " << sitemName << "," << sprice << " " << squantity << endl;

            // increment the updated index for the next item
            updatedIndex++;
        }

        infile.close();
        tempfile.close();

        if (itemFound) {
            remove(filename.c_str());  // remove the current file
            rename("temp.txt", filename.c_str());  //rename the temporry updated data wali file with previous original file
        }
        else {
            cout << "Item not found in the menu!" << endl;
            
        }
    }


    //f function to place order
    void placeOrder() {
        string categoryChoice, itemName;
        int quantity;
        bool done = false;

        do {
            do {
                // get category choice
                cout << "Choose Category (Vegetarian/Vegan/Gluten-Free/Specialty/Drinks): ";
                cin >> categoryChoice;
                system("cls");

                if (categoryChoice == "Vegetarian") {
                    vegetarianMenu.displayMenu();  // display menu
                    done = true;
                }
                else if (categoryChoice == "Vegan") {
                    veganMenu.displayMenu();
                    done = true;
                }
                else if (categoryChoice == "Gluten-Free") {
                    glutenFreeMenu.displayMenu();
                    done = true;
                }
                else if (categoryChoice == "Specialty") {
                    specialtyMenu.displayMenu();
                    done = true;
                }
                else if (categoryChoice == "Drinks") {
                    drinksMenu.displayMenu();
                    done = true;
                }
                else {
                    cout << "Invalid category! Please Enter Again: " << endl;
                }
            } while (!done);
            start:  // label to handle incorrect item name
            cout << "Enter Item to Add to Order: ";
            cin.ignore();
            getline(cin, itemName);

            cout << "Enter Quantity: ";
            cin >> quantity;

            bool itemAdded = false;

            if (categoryChoice == "Vegetarian") {
                itemAdded = orderItem(vegetarianMenu, itemName, quantity);  // item added to otder
                if (itemAdded) {
                    updateStock("VegetarianMenu.txt", itemName, quantity);  // if item is added then update stock quantities
                }
            }
            else if (categoryChoice == "Vegan") {
                itemAdded = orderItem(veganMenu, itemName, quantity);   // item added to otder
                if (itemAdded) {
                    updateStock("VeganMenu.txt", itemName, quantity);  // if item is added then update stock quantities
                }
            }
            else if (categoryChoice == "Gluten-Free") {
                itemAdded = orderItem(glutenFreeMenu, itemName, quantity);
                if (itemAdded) {
                    updateStock("GlutenMenu.txt", itemName, quantity);  // if item is added then update stock quantities
                }
            }
            else if (categoryChoice == "Specialty") {
                itemAdded = orderItem(specialtyMenu, itemName, quantity);
                if (itemAdded) {
                    updateStock("SpecialityMenu.txt", itemName, quantity);  // if item is added then update stock quantities
                }
            }
            else if (categoryChoice == "Drinks") {
                itemAdded = orderItem(drinksMenu, itemName, quantity);
                if (itemAdded) {
                    updateStock("DrinksMenu.txt", itemName, quantity);  // if item is added then update stock quantities
                }
            }

            if (!itemAdded) {
                cout << "Invalid item name" << endl;
                goto start;  // if item name is incorrect, then ask to enter again (goto label of start)
            }

            cout << "Do you want to add more items? (y/n): ";
            cin >> categoryChoice;
        } while (categoryChoice == "y" || categoryChoice == "Y");
        payment();
        printReceipt();
        completeOrder();
    }


    void payment() {
        double originalTotalPrice = totalPrice;  // store original total price before any deductions

        do {
            cout << "Total Price: $" << originalTotalPrice << endl;  // use original total price here
            cout << "Enter Payment Amount: ";
            double pay;
            cin >> pay; // get payment amount from customer

            if (pay >= totalPrice) {
                paymentStatus = true;
                system("cls");  // clear screen
                cout << "Payment Successful! Change: $" << pay - totalPrice << endl;

                // sfter successful payment, ask for customer ID

            customer:  // label is customer does not exist then register customer and ask again for id
                ifstream customerFile("CustomerData.txt");
                if (!customerFile) {
                    cerr << "Error opening CustomerData.txt" << endl;
                    return;
                }

                // get customer id to add loyalty points, give discount, and
                cout << "===========================" << endl;
                cout << "--- List of Customers ---" << endl;
                cout << "===========================" << endl;
                string line;
                while (getline(customerFile, line)) {
                    stringstream ss(line);  // get complete line
                    string index, customerID, name, contact, preferences;
                    int loyaltyPoints;

                    // read each field from the line (index, customerID, name, contact, preferences, loyaltyPoints)
                    ss >> index >> customerID >> name >> contact >> preferences >> loyaltyPoints;

                    // display customer information
                    cout << "Customer ID: " << customerID << ", Name: " << name << endl;
                }
                customerFile.close();

                string enteredID;
                bool customerFound = false;
                int updatedLoyaltyPoints = 0;

                // Ask for customer ID and check if it exists
                do {
                start:  // label if customer does not exist then register customer and get id again
                    cout << "Enter Customer ID: ";
                    cin >> enteredID;
                    Customer customer;  // create customer object to check ID
                    customer.findID(enteredID);  // find required id in file

                    if (!customer.found) {
                        system("cls");  // clear screem
                        cout << "Customer ID not found. Register the Customer First" << endl;
                        customer.registerCustomer();  
                        goto customer;   // register customer and then again go to start and ask for id
                    }
                    else {
                        customerFound = true;
                        // calculate the loyalty points for this customer based on the total price spent
                        updatedLoyaltyPoints = static_cast<int>(totalPrice / 50);  // 1 point for 50 $

                    }
                } while (!customerFound);

                // now update the customer's loyalty points in CustomerData.txt
                ifstream infile("CustomerData.txt");
                ofstream tempfile("temp.txt");  // open temporary file and save updated loyalty points

                if (!infile || !tempfile) {
                    cerr << "Error opening files!" << endl;
                    return;
                }

                bool customerUpdated = false;
                while (getline(infile, line)) {
                    stringstream ss(line);
                    string index, customerID, name, contact, preferences;
                    int loyaltyPoints;

                    ss >> index >> customerID >> name >> contact >> preferences >> loyaltyPoints;

                    // if this is the customer we are updating
                    if (customerID == enteredID) {
                        loyaltyPoints += updatedLoyaltyPoints;  // Update loyalty points
                        customerUpdated = true;
                        cout << "\nLoyalty points updated! New loyalty points: " << loyaltyPoints << endl;
                        cout << "Discount: $" << loyaltyPoints << endl;

                    }

                    // write the updated line to the temporary file
                    tempfile << index << " " << customerID << " " << name << " " << contact << " " << preferences << " " << loyaltyPoints << endl;
                    totalPrice -= loyaltyPoints;  // subtract loyalty points from total price
                }

                infile.close();
                tempfile.close();

                if (customerUpdated) {
                    // replace the original file with the updated data
                    remove("CustomerData.txt");
                    rename("temp.txt", "CustomerData.txt");
                }
                else {
                    cout << "Customer ID not found for updating loyalty points!" << endl;
                }

                // now save the order details for the customer in CustomerOrderRecord.txt
                ofstream orderRecord("CustomerOrderRecord.txt", ios::app);
                if (!orderRecord) {
                    cerr << "Error opening CustomerOrderRecord.txt" << endl;
                    return;
                }

                // write customer order details
                orderRecord << "Customer ID: " << enteredID << endl;
                orderRecord << "Ordered Items:" << endl;
                for (int i = 0; i < itemCount; i++) {
                    orderRecord << "\t" << itemNames[i] << " x " << itemQuantities[i]
                        << " - $" << itemPrices[i] * itemQuantities[i] << endl;
                }
                orderRecord << "Total Spending: $" << totalPrice << endl;
                orderRecord << "---------------------------------" << endl;

                orderRecord.close();
                cout << "Order saved to CustomerOrderRecord.txt" << endl;

                // update sales data after successful payment
                updateSalesData();

                // save sales data to file
                saveSalesData();

            }
            else {
                // if payment is less than total price, then give error and ask for full payment
                cout << "Please pay the full amount: $" << totalPrice - pay << endl;
            }
        } while (!paymentStatus);  // loop untill payment is not done

    }
     // function to print receipt
    void printReceipt() {
    int ch;
    if (!paymentStatus) {
        cout << "Payment not completed." << endl;
        return;
    }
    cout << "===================" << endl;
    cout << "---Order Receipt---" << endl;
    cout << "===================" << endl;
    cout << "Order ID: " << ++orderCounter << endl;
    for (int i = 0; i < itemCount; i++) {
        cout << "\t" << itemNames[i] << " x " << itemQuantities[i]
            << " - $" << itemPrices[i] * itemQuantities[i] << endl;
    }
    cout << "Total Price: $" << totalPrice << endl;
    cout << "Thank you for your order!" << endl;
    cout << "----------------------------" << endl;
    cout << "\nPress 0 to exit: ";
    cin >> ch;
    system("cls");  // clear screen
}

    void completeOrder() {
        if (!paymentStatus) {
            cout << "Cannot mark order as completed. Payment pending." << endl;
            return;
        }
        cout << "Order marked as completed!" << endl;
    }

    // function to generate and display the sales report
    void generateSalesReport() {
        // declare arrays to store sales data
        string itemNames[MAX_ITEMS];
        int itemCounts[MAX_ITEMS] = { 0 };
        double itemRevenues[MAX_ITEMS] = { 0.0 };

        int totalOrders = 0;
        double totalRevenue = 0.0;
        int currentItemIndex = 0;

        // open the sales file
        ifstream salesFile("sales_data.txt");
        if (!salesFile) {
            cerr << "Error opening sales_data.txt" << endl;
            return;
        }

        // read sales data into arrays
        string line;
        while (getline(salesFile, line)) {
            stringstream ss(line);
            string itemName;
            int count;
            double revenue;

            if (ss >> itemName >> count >> revenue) {
                itemNames[currentItemIndex] = itemName;
                itemCounts[currentItemIndex] = count;
                itemRevenues[currentItemIndex] = revenue;
                currentItemIndex++;
            }
            else if (line.find("TotalOrders") != string::npos) {
                // write total orders and revenue
                ss.clear();
                ss.str(line);
                string dummy;
                ss >> dummy >> totalOrders >> dummy >> totalRevenue;
            }
        }
        salesFile.close();

        // find the most popular item
        string mostPopularItem;
        int highestOrderCount = 0;
        for (int i = 0; i < currentItemIndex; i++) {
            if (itemCounts[i] > highestOrderCount) {
                highestOrderCount = itemCounts[i];
                mostPopularItem = itemNames[i];
            }
        }

        // display the sales report
        cout << "--- Sales Report ---" << endl;
        cout << "Total Orders: " << totalOrders << endl;
        cout << "Total Revenue: $" << totalRevenue << endl;
        cout << "Most Popular Item: " << mostPopularItem
            << " (Ordered " << highestOrderCount << " times)" << endl;
    }


    // save sale data
    void saveSalesData() {
        ofstream salesFile("sales_data.txt", ios :: app);
        if (!salesFile) {
            cerr << "Error opening sales data file!" << endl;
            return;
        }

        salesFile << "Total Sales: $" << totalSales << endl;
        salesFile << "Total Orders: " << totalOrders << endl;

        salesFile << "Most Popular Items:" << endl;
        for (int i = 0; i < maxOrderItems; i++) {
            if (orderedItems[i] != "") {
                salesFile << orderedItems[i] << " - " << itemOrderCount[i] << " orders" << endl;
            }
        }

        salesFile.close();
    }


    void updateSalesData() {
        // declare arrays to store sales data
        string itemNames[MAX_ITEMS];
        int itemCounts[MAX_ITEMS] = { 0 };
        double itemRevenues[MAX_ITEMS] = { 0.0 };

        int totalOrders = 0;
        double totalRevenue = 0.0;
        int currentItemIndex = 0; // Tracks the number of unique items

        // open the sales file
        fstream salesFile("sales_data.txt", ios::in);
        if (!salesFile) {
            cerr << "Error opening sales_data.txt" << endl;
            return;
        }

        // read existing sales data into arrays
        string line;
        while (getline(salesFile, line)) {
            stringstream ss(line);
            string itemName;
            int count;
            double revenue;

            if (ss >> itemName >> count >> revenue) {
                itemNames[currentItemIndex] = itemName;
                itemCounts[currentItemIndex] = count;
                itemRevenues[currentItemIndex] = revenue;
                currentItemIndex++;
            }
            else if (line.find("TotalOrders") != string::npos) {
                // parse total orders and revenue
                ss.clear();
                ss.str(line);
                string dummy;
                ss >> dummy >> totalOrders >> dummy >> totalRevenue;
            }
        }
        salesFile.close();

        // update the arrays with the current order details
        for (int i = 0; i < itemCount; i++) {
            bool found = false;
            for (int j = 0; j < currentItemIndex; j++) {
                if (itemNames[j] == itemNames[i]) {
                    // Update existing item count and revenue
                    itemCounts[j] += itemQuantities[i];
                    itemRevenues[j] += itemPrices[i] * itemQuantities[i];
                    found = true;
                    break;
                }
            }

            if (!found) {
                // add new item to the arrays
                if (currentItemIndex < MAX_ITEMS) {
                    itemNames[currentItemIndex] = itemNames[i];
                    itemCounts[currentItemIndex] = itemQuantities[i];
                    itemRevenues[currentItemIndex] = itemPrices[i] * itemQuantities[i];
                    currentItemIndex++;
                }
                else {
                    cerr << "Error: Maximum item limit reached!" << endl;
                    return;
                }
            }
        }

        // update total orders and revenue
        totalOrders++;
        totalRevenue += totalPrice;

        // write updated data back to sales_data.txt
        ofstream outFile("sales_data.txt", ios::trunc);
        for (int i = 0; i < currentItemIndex; i++) {
            outFile << itemNames[i] << " " << itemCounts[i] << " " << itemRevenues[i] << endl;
        }
        outFile << "TotalOrders " << totalOrders << " TotalRevenue " << totalRevenue << endl;
        outFile.close();
    }

};

int Order::orderCounter = 0;
double Order::totalSales = 0;
int Order::totalOrders = 0;
string Order::orderedItems[maxOrderItems]; 
int Order::itemOrderCount[maxOrderItems] = {};