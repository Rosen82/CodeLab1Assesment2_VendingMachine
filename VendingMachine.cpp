// C++ Vending Machine Application
// This program simulates a basic vending machine with a console interface.

#include <iostream>  // For input/output operations (cout, cin)
#include <string>    // For using the string class
#include <vector>    // For using the vector container
#include <map>       // For storing the inventory with key-value pairs (Code -> Item)
#include <iomanip>   // For output formatting (setprecision)
#include <limits>    // For numeric_limits (used in input validation)
#include <cctype>    // For toupper function to make input case-insensitive
#include <algorithm> // For std::transform
#include <cstdlib>   // For system()

using namespace std;

// --- Structure for the Items ---
struct Item {
    string name;     // Name of the product
    double price;    // Price of the product
    int stock;       // How many of this item are left in the machine
    string category; // Category for better menu organisation
};

// --- The Vending Machine Class ---
class VendingMachine {
private:
    // These are only accessible from within the class itself.
    map<string, Item> inventory; // A map to store items.
    double currentBalance;       // The amount of money the user has inserted.

    // Suggests a complementary item based on the category of the purchased item.
    void suggestPurchase(const string& purchasedCategory) {
        if (purchasedCategory == "Hot Drinks") {
            // Check if the suggested item exists and is in stock
            if (inventory.count("E1") && inventory.at("E1").stock > 0) {
                cout << "Suggestion: A hot drink goes great with some 'Shortbread' [E1]!\n";
            }
        }
        else if (purchasedCategory == "Crisps") {
            // Check if a suggested item is in stock
            if (inventory.count("A1") && inventory.at("A1").stock > 0) {
                cout << "Suggestion: Feeling thirsty? Why not add a 'Coca-Cola' [A1]?\n";
            }
        }
    }

public: // --- Public Interface ---
    // These functions can be called from outside the class (e.g., from main).

    // Constructor: Initialises the machine and populates the inventory.
    VendingMachine() : currentBalance(0.0) {
        // Populating the inventory with items
        inventory.emplace("A1", Item{"Coca-Cola", 1.50, 10, "Soft Drinks"});
        inventory.emplace("A2", Item{"Pepsi", 1.50, 2, "Soft Drinks"});
        inventory.emplace("A3", Item{"Water", 1.00, 15, "Soft Drinks"});

        inventory.emplace("B1", Item{"Walkers Crisps", 0.90, 20, "Crisps"});
        inventory.emplace("B2", Item{"Pringles", 1.80, 8, "Crisps"});

        inventory.emplace("C1", Item{"Galaxy", 1.20, 12, "Chocolate"});
        inventory.emplace("C2", Item{"Snickers", 1.10, 0, "Chocolate"});
        inventory.emplace("C3", Item{"Dairy Milk", 1.20, 15, "Chocolate"});

        inventory.emplace("D1", Item{"Coffee", 2.50, 7, "Hot Drinks"});
        inventory.emplace("D2", Item{"Tea", 2.00, 9, "Hot Drinks"});
        inventory.emplace("D3", Item{"Cappuccino", 2.80, 10, "Hot Drinks"});

        inventory.emplace("E1", Item{"Shortbread", 0.80, 10, "Biscuits"});
    }

    // Displays the main menu with all items, categorised for readability.
    void displayMenu() const {
        cout << "========================================\n";
        cout << "        WELCOME TO THE VENDING MACHINE \n";
        cout << "========================================\n";

        map<string, vector<pair<string, Item>>> categorizedItems; // Category -> List of (Code, Item) pairs
        for (const auto& pair : inventory) {
            categorizedItems[pair.second.category].push_back(pair);
        }
        // Display items category.
        for (const auto& categoryPair : categorizedItems) {
            cout << "\n--- " << categoryPair.first << " ---\n";
            for (const auto& itemPair : categoryPair.second) {
                cout << "[" << itemPair.first << "] " << setw(18) << left << itemPair.second.name
                     << " - GBP " << fixed << setprecision(2) << itemPair.second.price;
                if (itemPair.second.stock == 0) {
                    cout << " [OUT OF STOCK]";
                }
                cout << "\n";
            }
        }
        cout << "========================================\n";
    }

    // Adds money to the user's current balance.
    void insertMoney(double amount) {
        if (amount > 0) {
            currentBalance += amount;
            cout << "You inserted GBP " << fixed << setprecision(2) << amount << ". ";
        } else {
            cout << "Invalid amount. Please insert a positive value.\n";
        }
    }

    // Processes the user's item selection.
    void makeSelection(const string& code) {
        // Check if the provided code exists in the inventory.
        if (inventory.find(code) == inventory.end()) {
            cout << "\nError: Invalid selection code. Please try again.\n";
            return;
        }

        Item& selectedItem = inventory.at(code); // Reference to the selected item.

        // Check if the item is in stock.
        if (selectedItem.stock <= 0) {
            cout << "\nSorry, '" << selectedItem.name << "' is out of stock.\n";
            return;
        }

        // Check if the user has inserted enough money.
        if (currentBalance < selectedItem.price) {
            cout << "\nError: Insufficient funds. You need GBP "
                 << fixed << setprecision(2) << selectedItem.price
                 << " but only have GBP " << currentBalance << ".\n";
            return;
        }

        // If all checks pass, dispense the item.
        currentBalance -= selectedItem.price;
        selectedItem.stock--;

        cout << "\n*Clunk*... Dispensing one '" << selectedItem.name << "'. Enjoy!\n";
        suggestPurchase(selectedItem.category); // Offer a suggestion for another purchase.
    }

    // Returns any remaining balance to the user.
    double returnChange() {
        double changeToReturn = currentBalance;
        if (changeToReturn > 0) {
            cout << "\nReturning your change: GBP " << fixed << setprecision(2) << changeToReturn << ".\n";
        }
        currentBalance = 0.0;
        return changeToReturn;
    }

    // Getter for the current balance.
    double getBalance() const {
        return currentBalance;
    }
};

// --- Helper Function to get validated numeric input ---
void getValidatedMoneyInput(VendingMachine& machine) {
    double amount;
    cout << "Enter amount to insert (e.g., 2.50): GBP ";
    cin >> amount;

    // Loop until valid numeric input is received.
    while (cin.fail()) {
        cout << "Invalid input. Please enter a number: ";
        cin.clear(); // Clear the error flag on cin.
        cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Discard the bad input.
        cin >> amount;
    }
    machine.insertMoney(amount);
}

// --- Main Function ---
int main() {
    VendingMachine machine;
    bool isRunning = true;

    while (isRunning) {
        // Clear the console for a cleaner interface.
        system("cls"); 
        
        machine.displayMenu(); // Display the vending machine menu

        cout << "Your current balance: GBP " << fixed << setprecision(2) << machine.getBalance() << "\n\n";

        cout << "Choose an option:\n";
        cout << "1. Insert Money\n";
        cout << "2. Make a Selection\n";
        cout << "3. Finish and Get Change\n";
        cout << "Your choice: ";

        int choice; // User's choice input
        cin >> choice;

        // Input validation for the main menu choice.
        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            choice = 0; // Set to a value that will trigger the default case.
        }

        // Process the user's choice.
        cout << "\n"; // New line for better readability.
        switch (choice) {
            // Insert Money
            case 1: {
                getValidatedMoneyInput(machine);
                break;
            }
            // Make a Selection
            case 2: {
                cout << "Enter the code for your selection (e.g., A1): ";
                string code;
                cin >> code;
                // Convert input to uppercase to make it case-insensitive.
                transform(code.begin(), code.end(), code.begin(), ::toupper);
                machine.makeSelection(code);
                break;
            }
            // Finish and Get Change
            case 3: {
                machine.returnChange();
                cout << "\nThank you for using the vending machine!\n";
                isRunning = false;
                break;
            }
            // Invalid choice
            default: {
                cout << "\nInvalid choice. Please enter 1, 2, or 3.\n";
                break;
            }
        }

        // Wait for user input before continuing to the next loop iteration.
        if (isRunning) {
            cout << "\nPress Enter to continue...";
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Clear any leftover input.
            cin.get(); // Wait for the user to press Enter.
        }
    }

    return 0;
}
// End of the Vending Machine Application