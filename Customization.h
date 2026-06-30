#pragma once
#include<iostream>
#include"Menu.h"
#include"Global.h"
using namespace std;
class Customization : public Menu {
private:
    int itemCount;
    Menu items[maxItems];

public:
    Customization() : itemCount(0) {
        custMenu();
    }
    void custMenu() {
        items[itemCount++] = Menu(index,"Topping of Cheese", 0.99, 30);
        items[itemCount++] = Menu(index,"Topping of Chocolate", 0.99, 20);
        items[itemCount++] = Menu(index,"Topping of Sprinkles", 0.99, 25);
        items[itemCount++] = Menu(index,"Extra Slides", 0.99, 35);
    }
    void displayMenu() override {
        cout << "Customization: " << endl;
        for (int i = 0; i < itemCount; i++) {
            cout << "\t" << i + 1 << ". " << items[i].itemName << " - $" << items[i].price << " Available(" << items[i].quantity << ")" << endl;
        }
    }
    void order() {
        int choice;
        cout << "Enter Your Choice: ";
        cin >> choice;
        cout << "Item added to Cart" << endl;
    }
};
