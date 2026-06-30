#pragma once
#include<iostream>
#include<Windows.h>
#include "Order.h"
#include "Vegetarian.h"
#include "Vegan.h"
#include "GlutenFree.h"
#include "speciality.h"
#include "drinks.h"
#include "Customer.h"
#include <fstream>
#include <string>
using namespace std;

class mainMenu {
public:
    void mainPage() {
        Order order;
        char ch;
        do {
            cout << "============================" << endl;
            cout << "---Welcome to CampusBites---" << endl;
            cout << "============================" << endl;
            cout << "\n1. Place an Order" << endl;
            cout << "2. Add Menu Item" << endl;
            cout << "3. Update Prices and Availability" << endl;
            cout << "4. Update Customer Data" << endl;
            cout << "5. Generate Sales Report" << endl;
            cout << "6. Customer Order Data" << endl;
            cout << "7. Register Customer" << endl;
            cout << "8. Exit" << endl;
            cout << "Enter Your Choice: ";
            cin >> ch;

            switch (ch) {
            case '1':
                system("cls");  // clear screen
                cout << "====================" << endl;
                cout << "---Place an Order---" << endl;
                cout << "====================\n" << endl;
                order.placeOrder(); // call placeOrder() method from Order class
                break;

            case '2':
                system("cls");  // clear screen
                cout << "=====================" << endl;
                cout << "---Menu Management---" << endl;
                cout << "=====================" << endl;
                addMenuItem();
                cout << "Press 0 to Return to Main Menu: ";
                cin >> ch;
                system("cls");
                break;

            case '3':
                system("cls");
                cout << "=====================" << endl;
                cout << "---Menu Management---" << endl;
                cout << "=====================" << endl;
                updateMenu();
                cout << "Press 0 to Return to Main Menu: ";
                cin >> ch;
                system("cls");
                break;

            case '4':
                system("cls");
                updateCustomerData();
                cout << "Press 0 to return to Main Menu ";
                cin >> ch;
                system("cls");
                break;

            case '5':
                system("cls");
                cout << "==========================" << endl;
                cout << "     ---Sales Report---   " << endl;
                cout << "==========================" << endl;
                order.generateSalesReport();
                cout << "Press 0 to return to Main Menu ";
                cin >> ch;
                system("cls");
                break;

            case '6':
                system("cls");
                cout << "==========================" << endl;
                cout << "---Customers Order Data---" << endl;
                cout << "==========================" << endl;
                showCustomerOrderData();
                cout << "Press 0 to return to Main Menu ";
                cin >> ch;
                system("cls");
                break;

            case '7':
                system("cls");
                c1.registerCustomer();
                cout << "Press 0 to return to Main Menu ";
                cin >> ch;
                system("cls");
                break;

            case '8':
                cout << "Exiting program." << endl;
                break;
            default:
                cout << "Invalid choice. Please try again." << endl;
                break;
            }
        } while (ch != '8'); 
    }

private:
    void addMenuItem() {
        char categoryChoice;
        cout << "Choose Category (V = Vegetarian, G = Vegan, F = Gluten-Free, S = Specialty, D = Drinks): ";
        cin >> categoryChoice;
        cin.ignore(); 

        string itemName;
        double itemPrice;
        int itemQuantity;

        switch (categoryChoice) {
        case 'V':
            vegetarianMenu.addItem();
            break;
        case 'G':
            veganMenu.addItem();
            break;
        case 'F':
            glutenFreeMenu.addItem();
            break;
        case 'S':
            specialtyMenu.addItem();
            break;
        case 'D':
            drinksMenu.addItem();
            break;
        default:
            cout << "Invalid category!" << endl;
        }
    }

    void updateCustomerData() {
        getCustomers();
        string customerID;
        cout << "\nEnter Customer ID: ";
        cin >> customerID;
        c1.updateCustomerDetails(customerID);
    }

    void showCustomerOrderData() {
        ifstream orderFile("CustomerOrderRecord.txt");
        if (!orderFile) {
            cerr << "Error opening CustomerOrderRecord.txt" << endl;
            return;
        }

        string line;
        while (getline(orderFile, line)) {
            cout << line << endl;
        }
        orderFile.close();
    }
    void getCustomers() {
        ifstream customerFile("CustomerData.txt");
        if (!customerFile) {
            cerr << "Error opening CustomerData.txt" << endl;
            return;
        }
        cout << "===========================================================================" << endl;
        cout << "                             --- List of Customers ---                                                          " << endl;
        cout << "===========================================================================" << endl;
        string line;
        while (getline(customerFile, line)) {
            stringstream ss(line);
            string index, customerID, name, contact, preferences;
            int loyaltyPoints;

            ss >> index >> customerID >> name >> contact >> preferences >> loyaltyPoints;

            cout << "Customer ID: " << customerID << ", Name: " << name << ", Contact: " << contact << ", Dietary Preference: " << preferences << endl;
        }
        customerFile.close();
    }

    void updateMenu() {
        char cChoice;
        cout << "Choose Category (V = Vegetarian, G = Vegan, F = Gluten-Free, S = Specialty, D = Drinks): ";
        cin >> cChoice;

        Menu* category = nullptr;

        switch (cChoice) {
        case 'V': {
            category = new Vegetarian;
            break;
        }
        case 'G': {
            category = new Vegan;
            break;
        }
        case 'F': {
            category = new Gluten;
            break;
        }
        case 'S': {
            category = new speciality; 
            break;
        }
        case 'D': {
            category = new drinks;
            break;
        }
        default:
            cout << "Invalid category!" << endl;
            return; 
        }

        if (category) {
            category->updateItems();
            delete category;
        }
    }

    Vegetarian vegetarianMenu;
    Vegan veganMenu;
    Gluten glutenFreeMenu;
    speciality specialtyMenu;
    drinks drinksMenu;
    Customer c1;
};
