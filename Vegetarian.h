#pragma once
#include <iostream>
#include <fstream>
#include "Menu.h"
#include "Global.h"

using namespace std;

class Vegetarian : public Menu {
private:
    int itemCount;
    Menu items[maxItems];
    int index;

public:
    Vegetarian() : itemCount(0), index(1) {
        if (!loadVegetarian()) {  //check in the constructor, automatically check if there are no menu items
            cout << "No existing menu found. Please add items to create the menu." << endl;
            addInitialItems(); // add new menu items if there are no menu items available
        }
    }

    //function to load menu data
    bool loadVegetarian() {
        ifstream infile("VegetarianMenu.txt");
        if (!infile) {
            return false;
        }

        int sindex;
        string sitemName;
        double sprice;
        int squantity;

        while (infile >> sindex >> ws && getline(infile, sitemName, ',') && infile >> sprice >> squantity) {
            if (itemCount >= maxItems) {
                cerr << "Menu item limit reached." << endl;
                break;
            }
            items[itemCount++] = Menu(sindex, sitemName, sprice, squantity);
            index = max(index, sindex + 1);
        }
        infile.close();
        return true;
    }

    //function to save vegetarian data
    void saveVegetarian(const Menu& menuItem) {
        ofstream outfile("VegetarianMenu.txt", ios::app);
        if (!outfile) {
            cerr << "Error saving to file!" << endl;
            return;
        }
        //object of menu so that it can be saved and later ordered and accessed
        outfile << menuItem.index << " " << menuItem.itemName << "," << menuItem.price << " " << menuItem.quantity << endl;
        outfile.close();
    }

    //function to add starting items if there are no items in menu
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

            // create object of menu and pass item name, price and quantity
            Menu newItem(index++, itemName, price, quantity);
            items[itemCount++] = newItem;  //increment in items array and equal details to array
            saveVegetarian(newItem);  // save the new item using function

            cout << "Item added successfully." << endl;
            cout << "Do you want to add more items? (y/n): ";
            cin >> choice;
        } while (choice != "n" && choice != "N"); // loop untill user select N
    }

    //function to display menu (polymorphism)
    void displayMenu() override {
        cout << "Vegetarian Menu:" << endl;

        for (int i = 0; i < itemCount; i++) {
            cout << "\t" << items[i].index << ". " << items[i].itemName << " - $" << items[i].price << " Available(" << items[i].quantity << ")" << endl;
        }
    }

    //function to add new item in menu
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
            // same logic as used in addInitialItems() function
            Menu newItem(index++, itemName, price, quantity);
            items[itemCount++] = newItem;
            saveVegetarian(newItem);

            cout << "Item added successfully." << endl;
            cout << "Do you want to add more items? (y/n): ";
            cin >> choice;
        } while (choice != "n" && choice != "N");
    }


    int getItemCount() const {
        return itemCount;
    }

    //helper function to get items for order
    const Menu* getItems() const {
        return items;
    }

    // function to update item prices and stock
    void updateItems() override{
        ifstream file("VegetarianMenu.txt");
        if (!file) {
            cerr << "No such file found" << endl;
            return;
        }

        //initialize all attributes to access file and update
        int sindex, squantity;
        string sitemName;
        double sprice;
        int requiredIndex;
        string updatedContent;
        bool itemUpdated = false;

        // Display the menu before updating
        displayMenu();

        // Ask for index of item to update
        cout << "Enter Item index to Update price and availability: ";
        cin >> requiredIndex;

        // read all menu items and find the item to update
        // read data in straight line as same as saved in file
        while (file >> sindex >> ws && getline(file, sitemName, ',') && file >> sprice >> squantity) {
            if (sindex == requiredIndex) {
                itemUpdated = true;

                // display current values of the item
                cout << "Current details of item " << requiredIndex << ": " << endl;
                cout << "Item Name: " << sitemName << ", Price: " << sprice << ", Quantity: " << squantity << endl;

                // ssk user for new price and quantity
                cout << "Enter new price: ";
                cin >> sprice;
                cout << "Enter new quantity: ";
                cin >> squantity;

                // prepare updated content in line
                updatedContent += to_string(sindex) + " " + sitemName + "," + " " + to_string(sprice) + " " + to_string(squantity) + "\n";
            }
            else {
                // if it is not that item, then remain its original detail
                updatedContent += to_string(sindex) + " " + sitemName + "," + " " + to_string(sprice) + " " + to_string(squantity) + "\n";
            }
        }

        file.close();

        // if the item was found and updated, save the updated data back to file
        if (itemUpdated) {
            // write updated menu to file
            ofstream outfile("VegetarianMenu.txt");
            if (!outfile) {
                cerr << "No file exist" << endl;
                return;
            }

            //write the updatedContent line in file for updated details
            outfile << updatedContent;
            outfile.close();
            cout << "Menu item updated successfully." << endl;
        }
        else {
            cout << "Item not found." << endl;
        }
    }

    friend void MenuItems();
    friend class Order;
};
