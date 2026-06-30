#pragma once
#include <iostream>
#include <fstream>
#include<sstream>
#include "Menu.h"
#include "Global.h"

using namespace std;

class speciality : public Menu {
private:
    int itemCount;
    Menu items[maxItems];
    int index;

public:
    speciality() : itemCount(0), index(1) {
        if (!loadSpeciality()) {
            cout << "No existing menu found. Please add items to create the menu." << endl;
            addInitialItems();
        }
    }

    bool loadSpeciality() {
        ifstream infile("SpecialityMenu.txt");
        if (!infile) {
            return false;
        }

        int sindex;
        string sitemName;
        double sprice;
        int squantity;

        itemCount = 0; 
        while (infile >> sindex >> ws && getline(infile, sitemName, ',') && infile >> sprice >> squantity) {
            if (itemCount >= maxItems) {
                cerr << "Menu item limit reached." << endl;
                break;
            }
            if (sitemName.empty() || sprice < 0 || squantity < 0) {
                continue; 
            }
            items[itemCount++] = Menu(sindex, sitemName, sprice, squantity);
            index = max(index, sindex + 1);
        }
        infile.close();
        return itemCount > 0;
    }


    void saveSpeciality(const Menu& menuItem) {
        ofstream outfile("specialityMenu.txt", ios::app);
        if (!outfile) {
            cerr << "Error saving to file!" << endl;
            return;
        }
        outfile << menuItem.index << " " << menuItem.itemName << "," << menuItem.price << " " << menuItem.quantity << endl;
        outfile.close();
    }

    void addInitialItems() {
        string choice;
        do {
            string itemName;
            double price;
            int quantity;

            cout << "Enter Item Name: ";
            getline(cin, itemName);

            cout << "Enter Price: ";
            cin >> price;

            cout << "Enter Quantity: ";
            cin >> quantity;

            if (itemCount >= maxItems) {
                cout << "Menu item limit reached." << endl;
                return;
            }

            Menu newItem(index++, itemName, price, quantity);
            items[itemCount++] = newItem;
            saveSpeciality(newItem);

            cout << "Item added successfully." << endl;
            cout << "Do you want to add more items? (y/n): ";
            cin.ignore();
            cin >> choice;
        } while (choice != "n" && choice != "N");
    }

    void displayMenu() override {
        cout << "speciality Menu:" << endl;

        for (int i = 0; i < itemCount; i++) {
            cout << "\t" << items[i].index << ". " << items[i].itemName << " - $" << items[i].price << " Available(" << items[i].quantity << ")" << endl;
        }
    }

    void addItem() {
        string choice;
        do {
            string itemName;
            double price;
            int quantity;

            cout << "Enter Item Name: ";
            getline(cin, itemName);

            cout << "Enter Price: ";
            cin >> price;
            cin.ignore();

            cout << "Enter Quantity: ";
            cin >> quantity;
            cin.ignore();

            if (itemCount >= maxItems) {
                cout << "Menu item limit reached." << endl;
                return;
            }

            Menu newItem(index++, itemName, price, quantity);
            items[itemCount++] = newItem;
            saveSpeciality(newItem);

            cout << "Item added successfully." << endl;
            cout << "Do you want to add more items? (y/n): ";
            cin >> choice;
        } while (choice != "n" && choice != "N");
    }


    int getItemCount() const {
        return itemCount;
    }

    const Menu* getItems() const {
        return items;
    }

    void updateItems() override{
        ifstream file("VegetarianMenu.txt");
        if (!file) {
            cerr << "No such file found" << endl;
            return;
        }

        int sindex, squantity;
        string sitemName;
        double sprice;
        int requiredIndex;
        string updatedContent;
        bool itemUpdated = false;

        displayMenu();

        cout << "Enter Item index to Update price and availability: ";
        cin >> requiredIndex;

        while (file >> sindex >> ws && getline(file, sitemName, ',') && file >> sprice >> squantity) {
            if (sindex == requiredIndex) {
                itemUpdated = true;

                cout << "Current details of item " << requiredIndex << ": " << endl;
                cout << "Item Name: " << sitemName << ", Price: " << sprice << ", Quantity: " << squantity << endl;

                cout << "Enter new price: ";
                cin >> sprice;
                cout << "Enter new quantity: ";
                cin >> squantity;

                updatedContent += to_string(sindex) + " " + sitemName + "," + " " + to_string(sprice) + " " + to_string(squantity) + "\n";
            }
            else {
                updatedContent += to_string(sindex) + " " + sitemName + "," + " " + to_string(sprice) + " " + to_string(squantity) + "\n";
            }
        }

        file.close();

        if (itemUpdated) {
            ofstream outfile("VegetarianMenu.txt");
            if (!outfile) {
                cerr << "Error opening file to save updated menu!" << endl;
                return;
            }
            outfile << updatedContent;
            outfile.close();
            cout << "Menu item updated successfully." << endl;
        }
        else {
            cout << "Item with index " << requiredIndex << " not found." << endl;
        }
    }

    friend void MenuItems();
    friend class Order;
};
