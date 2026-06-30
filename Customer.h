#pragma once
#include <iostream>
#include <string>
#include <fstream>
#include "Person.h"
using namespace std;

class Customer : public Person {
private:
    int loyaltyPoints;
    string preferences;
    string customerID;
    int index;
public:
    Customer() : loyaltyPoints(0), preferences(""), customerID(""), index(0) {} 

    string getCustomerID() const {
        return customerID;
    }
    string getPreferences() const {
        return preferences;
    }
    int getIndex()const {
        return index;
    }
    string getName() const {
        return name;
    }

    bool found = false; //initially setting found to false for finding the ID

    //funciton to find customer id
    void findID(const string& customerID) {
        ifstream customerid("CustomerData.txt");
        if (!customerid) {
            cerr << "Error opening file" << endl;
            return;
        }
        string requiredID = customerID;
        string line;
        found = false;
        while (getline(customerid, line)) {
            if (line.find(requiredID) != string::npos) {
                found = true;
                break;
            }
        }
    }

    void registerCustomer() {
        cout << "--- Customer Registration ---" << endl;
        cout << "Enter Customer Name: ";
        cin.ignore();
        getline(cin, name);
        cout << "Enter Customer Contact: ";
        cin >> contact;
        cin.ignore();

        // do-while loop for the customer id
        do {
            cout << "Enter Customer ID (Example = C0001): ";
            cin >> customerID;
            findID(customerID); //calling function to find id, If already exist then get input again
            if (found) {
                cout << "Customer id already exist. Please enter again." << endl;
            }
        } while (found == true); 

        cout << "Enter Customer Preferences: (Vegetarian, Vegan, Gluten-Free) ";
        cin >> preferences;
        loyaltyPoints = 0; // set initial loyalty points to zero
        customerIndex(); // get customer index from CustomerData.txt file and store customer index
        cout << "Registration Successful! Customer ID: " << customerID << endl;
        saveData();// save all registered customer data
    }


    void customerIndex() {
        ifstream inFile("CustomerData.txt");
        index = 0;
        if (inFile.is_open()) {  //check if file is open then increment in index of registering customer
            string line;
            while (getline(inFile, line)) {
                index++;
            }
            inFile.close();
        }
        index++; // increment index of that customer
    }

    void display() const override {
        cout << "--- Customer Details ---" << endl;
        cout << "Name: " << name << endl;
        cout << "Contact: " << contact << endl;
        cout << "Preferences: " << preferences << endl;
        cout << "Loyalty Points: " << loyaltyPoints << endl;
        cout << "Customer ID: " << customerID << endl;
    }
    // save customer data
    void saveData() {
        ofstream file("CustomerData.txt", ios::app); //open file in append mode
        if (!file.is_open()) { //check if file is opened
            cerr << "Error" << endl;
            return;
        }

        //save customer data in straight line to access easily and find easily
        file << index << " " << customerID << " " << name << " " << contact << " " << preferences << " " << loyaltyPoints << endl;
        file.close();
        cout << "Customer data saved successfully." << endl;
    }

    void updateCustomerDetails(const string& customerID) {
        // Open the file to read and update customer data
        ifstream inFile("CustomerData.txt");
        if (!inFile) {
            cerr << "Error opening file." << endl;
            return;
        }

        // Temporary storage for updated customer details
        string line;
        bool foundCustomer = false;
        string updatedContent = "";

        while (getline(inFile, line)) {
            // split the line to check for the customerID
            stringstream ss(line);
            string fileCustomerID, name, contact, preferences;
            int index, loyaltyPoints;
            
            // read details from the file
            ss >> index >> fileCustomerID >> name >> contact >> preferences >> loyaltyPoints;

            // if current customer matches the customerID, update their details
            if (fileCustomerID == customerID) {
                foundCustomer = true;

                // enter new contact and preferences
                cout << "--- Update Customer Details ---" << endl;
                cout << "Enter New Contact (current: " << contact << "): ";
                cin >> contact;
                cin.ignore();

                cout << "Enter New Preferences (current: " << preferences << "): ";
                cin >> preferences;

                // re write update details in line
                updatedContent += to_string(index) + " " + customerID + " " + name + " " + contact + " " + preferences + " " + to_string(loyaltyPoints) + "\n";
            }
            else {
                // if customer not that, then remain as it is
                updatedContent += line + "\n";
            }
        }
        inFile.close();

        // if the customer was found, save the updated to  file
        if (foundCustomer) {
            ofstream outFile("CustomerData.txt");
            if (!outFile) {
                cerr << "Error opening file to write." << endl;
                return;
            }

            // write updated back to file
            outFile << updatedContent;
            outFile.close();

            cout << "Customer details updated successfully." << endl;
        }
        else {
            cout << "Customer ID not found!" << endl;
        }
    }
};