#include <iostream>
#include <ctime>
#include <iomanip>
#include <vector>
#include <cstdlib>
#include <algorithm>
using namespace std;

// Structure to store appliance details
struct Appliance {
    string name;
    float price;
    string company; // Added company name
};

// Structure to store bill details
struct Bill {
    string storeName;
    string storeAddress; // Added store address
    string storeContact; // Added store contact number
    string date;
    string customerName;
    string productName;
    string company; // Added company name
    float productPrice;
    int quantity; // Added quantity
    float totalAmount;
};

// Global vectors to store appliance prices and bill records
vector<Appliance> appliances;
vector<Bill> billRecords;

// Function declarations
float shop(const string& customerName);
void saveBillRecord(const Bill& bill);
void viewPurchaseHistory(const string& customerName);
void viewTotalBill(const string& customerName);

// Function to print centered text
void printCentered(const string& text, int width) {
    int length = text.length();
    int leftPadding = (width - length) / 2;
    cout << setw(leftPadding + length) << setfill(' ') << text << endl;
}

int main() {
    char start;
    char choice;

    // Initialize appliance prices and companies
    appliances = {
        {"Refrigerator", 40000, "Samsung"},
        {"Washing machine", 35000, "LG"},
        {"Television", 75000, "Sony"},
        {"Microwave", 30000, "Whirlpool"},
        {"Air conditioner", 19000, "Voltas"}
    };

    // Decorated welcome note
    cout << "********************************************" << endl;
    printCentered("WELCOME TO BVCOEK GENERAL STORE", 44);
    cout << "Contact: 1234567890" << endl; // Add contact number
    cout << "Address: XYZ Street, ABC City" << endl; // Add store address
    cout << "Get the Best Deals on Home Appliances!" << endl;
    cout << "********************************************" << endl;

startL:
    cout << "Please press H to start shopping for Home appliances" << endl;
start:
    cin >> start;

    if (start == 'h' || start == 'H') {
        string customerName;
        cout << "Enter your name: ";
        cin.ignore(); // Ignore the newline character from previous input
        getline(cin, customerName);

        float total = shop(customerName);
        time_t t = time(NULL);
        tm* tPtr = localtime(&t);

        // Print bill header
        cout << "********************************************" << endl;
        printCentered("BVCOEK GENERAL STORE", 44);
        cout << "Address: XYZ Street, ABC City" << endl; // Add store address
        cout << "Contact: 1234567890" << endl; // Add contact number
        cout << "Date of Purchase: " << tPtr->tm_mday << "/" << 1 + tPtr->tm_mon << "/" << 1900 + tPtr->tm_year << endl;
        cout << "Customer Name: " << customerName << endl;
        cout << "--------------------------------------------" << endl;
        cout << setw(20) << left << "Item" << setw(10) << "Quantity" << setw(10) << "Price" << endl;
        cout << "--------------------------------------------" << endl;

        // Print bill items
        for (const auto& record : billRecords) {
            cout << setw(20) << left << record.productName << setw(10) << record.quantity << setw(10) << fixed << setprecision(2) << record.productPrice << endl;
        }

        cout << "--------------------------------------------" << endl;

        // Print total
        cout << setw(30) << left << "Total Amount:" << setw(20) << total << endl;
        cout << "********************************************" << endl;

        Again:
        cout << "Do you want to shop again? (y/n)" << endl;
        cin >> choice;

        if (choice == 'y' || choice == 'Y') {
            goto startL;
        } else if (choice == 'n' || choice == 'N') {
            cout << "Would you like to view your purchase history or total bill of past purchases? (1 for history, 2 for total bill, any other key to exit)" << endl;
            int option;
            cin >> option;
            if (option == 1) {
                viewPurchaseHistory(customerName);
            } else if (option == 2) {
                viewTotalBill(customerName);
            }
            cout << "Thanks for shopping" << endl;
        } else {
            cout << "You have entered the wrong option, please press H" << endl;
            goto Again;
        }
    } else {
        cout << "You have entered the wrong option, please press H to start again" << endl;
        goto start;
    }
    return 0;
}

// Function to simulate the shopping process
float shop(const string& customerName) {
    char choice;
    int quantity;
    float bill = 0;

itemLevel:
    cout << "***SHOPPING MENU***" << endl;
    cout << "Please follow the instructions below:" << endl;
    for (int i = 0; i < appliances.size(); ++i) {
        cout << "| " << i+1 << ") Please enter '" << i+1 << "' to order " << appliances[i].name << " (Price: " << fixed << setprecision(2) << appliances[i].price << ", Company: " << appliances[i].company << ")" << endl; // Reflect company name
    }
    cin >> choice;

    // Validate user input
    int index = choice - '0';
    if (index < 1 || index > appliances.size()) {
        cout << "Invalid option, please try again" << endl;
        goto itemLevel;
    }

    cout << "Enter quantity: ";
    cin >> quantity;

    // Update bill with selected appliance and quantity
    Bill currentBill;
    currentBill.storeName = "BVCOEK GENERAL STORE";
    currentBill.storeAddress = "XYZ Street, ABC City"; // Add store address
    currentBill.storeContact = "1234567890"; // Add contact number
    currentBill.customerName = customerName;
    currentBill.date = ""; // This will be updated later
    currentBill.productName = appliances[index-1].name;
    currentBill.company = appliances[index-1].company; // Reflect company name
    currentBill.quantity = quantity; // Set quantity
    currentBill.productPrice = appliances[index-1].price * quantity; // Update product price based on quantity

    // Calculate total bill
    bill += currentBill.productPrice;

    time_t t = time(NULL);
    tm* tPtr = localtime(&t);
    currentBill.date += to_string(tPtr->tm_mday) + "/";
    currentBill.date += to_string(1 + tPtr->tm_mon) + "/";
    currentBill.date += to_string(1900 + tPtr->tm_year);

    currentBill.totalAmount = bill;

    saveBillRecord(currentBill);

    return bill;
}


// Function to save the bill record
void saveBillRecord(const Bill& bill) {
    billRecords.push_back(bill);
}

// Function to view purchase history for a specific customer
void viewPurchaseHistory(const string& customerName) {
    cout << "Purchase History for " << customerName << ":" << endl;
    for (const auto& bill : billRecords) {
        if (bill.customerName == customerName) {
            cout << "Date: " << bill.date << ", Product: " << bill.productName << " (" << bill.company << "), Quantity: " << bill.quantity << ", Price: " << fixed << setprecision(2) << bill.productPrice << endl; // Reflect company name
        }
    }
}

// Function to view the total bill of past purchases for a specific customer
void viewTotalBill(const string& customerName) {
    float totalBill = 0;
    for (const auto& bill : billRecords) {
        if (bill.customerName == customerName) {
            totalBill += bill.productPrice;
        }
    }
    cout << "Total Bill for " << customerName << " is: " << fixed << setprecision(2) << totalBill << endl;
}

