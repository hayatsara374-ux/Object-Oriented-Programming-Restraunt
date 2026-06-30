#pragma once
#include<iostream>
#include"Global.h"
using namespace std;

class Menu {
public:
	string itemName;
	double price;
	int quantity;
	int index;

	Menu(int i = 0, string name = "", double p = 0.0, int q = 0) : index(i), itemName(name), price(p), quantity(q) {}
	void setName(string n) {
		itemName = n;
	}
	void setPrice(double p) {
		price = p;
	}
	void setQuantity(int q) {
		quantity = q;
	}
	string getName() const{
		return itemName;
	}
	double getPrice() const{
		return price;
	}
	int getQuantity() const{
		return quantity;
	}

	//virtual function to allow polymorphism for different categories
	virtual void displayMenu() {
		int i = 0;
		cout << "\t" << i + 1 << ". " << itemName << " - $" << price << " Available(" << quantity << ")" << endl;
	}

	friend void MenuItems(); // friend function for menu items used in order
	friend class Order;	   // friend class to order 

	// vitual function to update prices and stock and allow polymorphism
	virtual void updateItems() {
		cout << "Update Menu Items" << endl;
	}
};