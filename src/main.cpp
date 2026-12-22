#include <iostream>
#include <sstream>
#include <string>
#include "models.hpp"
#include "custom_array.hpp"
#include <filesystem>
#include "persistence.hpp"

using namespace std;

void displayMenu() {
    cout << "\n========== PantryLink ==========\n";
    cout << "1. Register food batch\n";
    cout << "2. View inventory\n";
    cout << "3. Search food batch\n";
    cout << "4. Filter by category\n";
    cout << "5. Register shelter\n";
    cout << "6. Submit shelter request\n";
    cout << "7. Process next request\n";
    cout << "8. View claim history\n";
    cout << "9. View analytics\n";
    cout << "0. Exit\n";
}

int readNumber(const string& prompt, int minimum, int maximum) {
    string line;
    int number;
    char extra;

    while (true) {
        cout << prompt;

        if (!getline(cin, line)) {
            throw runtime_error("Input closed");
        }

        istringstream input(line);

        if (input >> number && !(input >> extra)
            && number >= minimum && number <= maximum) {
            return number;
        }

        cout << "Invalid number. Try again.\n";
    }
}

string readText(const string& prompt) {
    string text;

    while (true) {
        cout << prompt;

        if (!getline(cin, text)) {
            throw runtime_error("Input closed");
        }

        if (text.find_first_not_of(" \t") != string::npos) {
            return text;
        }

        cout << "This field cannot be empty.\n";
    }
}
bool validateDate(const string& date, int& expiryKey) {
    if (date.length() != 10 || date[4] != '-' || date[7] != '-') {
        return false;
    }

    for (int i = 0; i < 10; i++) {
        if (i == 4 || i == 7) continue;

        if (date[i] < '0' || date[i] > '9') {
            return false;
        }
    }

    int year = stoi(date.substr(0, 4));
    int month = stoi(date.substr(5, 2));
    int day = stoi(date.substr(8, 2));

    if (year < 1 || month < 1 || month > 12) {
        return false;
    }

    int daysInMonth[12] = {
        31, 28, 31, 30, 31, 30,
        31, 31, 30, 31, 30, 31
    };

    bool leapYear = (year % 400 == 0) ||
                    (year % 4 == 0 && year % 100 != 0);

    if (leapYear) {
        daysInMonth[1] = 29;
    }

    if (day < 1 || day > daysInMonth[month - 1]) {
        return false;
    }

    expiryKey = year * 10000 + month * 100 + day;
    return true;
}

void registerBatch(CustomArray<FoodBatch>& inventory) {
    FoodBatch batch{};

    batch.batchId = readNumber("Enter batch ID: ", 1, 2147483647);

    for (int i = 0; i < inventory.size(); i++) {
        if (inventory.get(i).batchId == batch.batchId) {
            cout << "Batch ID already exists.\n";
            return;
        }
    }

    batch.itemName = readText("Enter food name: ");
    batch.category = readText("Enter category: ");
    batch.totalQuantity = readNumber("Enter quantity: ", 1, 2147483647);
    batch.claimedQuantity = 0;

    while (true) {
        batch.expiryDate = readText("Enter expiry date (YYYY-MM-DD): ");

        if (validateDate(batch.expiryDate, batch.expiryKey)) {
            break;
        }

        cout << "Invalid date. Please use a valid YYYY-MM-DD date.\n";
    }

    inventory.pushBack(batch);

    cout << "Food batch registered successfully!\n";
}

void viewInventory(const CustomArray<FoodBatch>& inventory) {
    if (inventory.isEmpty()) {
        cout << "Inventory is empty.\n";
        return;
    }

    for (int i = 0; i < inventory.size(); i++) {
        const FoodBatch& batch = inventory.get(i);

        cout << "\nBatch ID: " << batch.batchId << "\n";
        cout << "Food name: " << batch.itemName << "\n";
        cout << "Category: " << batch.category << "\n";
        cout << "Quantity: " << batch.totalQuantity << "\n";
        cout << "Expiry date: " << batch.expiryDate << "\n";
    }
}
void registerShelter(CustomArray<Shelter>& shelters) {
    Shelter shelter{};

    shelter.shelterId = readNumber("Enter shelter ID: ", 1, 2147483647);

    for (int i = 0; i < shelters.size(); i++) {
        if (shelters.get(i).shelterId == shelter.shelterId) {
            cout << "Shelter ID already exists.\n";
            return;
        }
    }

    shelter.shelterName = readText("Enter shelter name: ");
    shelter.location = readText("Enter location: ");
    shelter.contact = readText("Enter contact: ");

    shelters.pushBack(shelter);

    cout << "Shelter registered successfully!\n";
}
void submitRequest(
    const CustomArray<Shelter>& shelters,
    CustomArray<ClaimRequest>& claims) {

    if (shelters.isEmpty()) {
        cout << "Register a shelter first.\n";
        return;
    }

    ClaimRequest request{};

    request.shelterId = readNumber("Enter shelter ID: ", 1, 2147483647);

    bool found = false;

    for (int i = 0; i < shelters.size(); i++) {
        if (shelters.get(i).shelterId == request.shelterId) {
            found = true;
            break;
        }
    }

    if (!found) {
        cout << "Shelter ID not found.\n";
        return;
    }

    request.requestId = readNumber("Enter request ID: ", 1, 2147483647);

    for (int i = 0; i < claims.size(); i++) {
        if (claims.get(i).requestId == request.requestId) {
            cout << "Request ID already exists in pending requests.\n";
            return;
        }
    }

    cout << "1. Request by category\n";
    cout << "2. Request by specific item\n";

    int type = readNumber("Choose request type: ", 1, 2);

    if (type == 1) {
        request.requestType = BY_CATEGORY;
        request.requestedCategory = readText("Enter category: ");
    } else {
        request.requestType = BY_ITEM;
        request.requestedItem = readText("Enter food name: ");
    }

    request.requestedQuantity =
        readNumber("Enter quantity: ", 1, 2147483647);

    request.requestTime = readText("Enter request time (YYYY-MM-DD HH:MM): ");

    claims.pushBack(request);

    cout << "Request submitted successfully!\n";
}
void searchBatch(const CustomArray<FoodBatch>& inventory) {
    int id = readNumber("Enter batch ID: ", 1, 2147483647);

    for (int i = 0; i < inventory.size(); i++) {
        const FoodBatch& batch = inventory.get(i);

        if (batch.batchId == id) {
            cout << "\nBatch ID: " << batch.batchId << "\n";
            cout << "Food name: " << batch.itemName << "\n";
            cout << "Category: " << batch.category << "\n";
            cout << "Quantity: " << batch.totalQuantity << "\n";
            cout << "Expiry date: " << batch.expiryDate << "\n";
            return;
        }
    }

    cout << "Batch not found.\n";
}

void filterByCategory(const CustomArray<FoodBatch>& inventory) {
    string category = readText("Enter category: ");
    bool found = false;

    for (int i = 0; i < inventory.size(); i++) {
        const FoodBatch& batch = inventory.get(i);

        if (batch.category == category) {
            cout << "\nBatch ID: " << batch.batchId << "\n";
            cout << "Food name: " << batch.itemName << "\n";
            cout << "Quantity: " << batch.totalQuantity << "\n";
            cout << "Expiry date: " << batch.expiryDate << "\n";

            found = true;
        }
    }

    if (!found) {
        cout << "No batches found in this category.\n";
    }
}
void viewClaimHistory() {
    CustomArray<ClaimRecord> history;

    const string filename = "data/claim_history.csv";
    error_code ec;

    bool exists = filesystem::exists(filename, ec);

    if (ec) {
        cout << "Could not check claim history file.\n";
        return;
    }

    if (!exists) {
        cout << "No claim history available yet.\n";
        return;
    }

    if (!Persistence::loadClaimHistory(filename, history)) {
        cout << "Could not load claim history.\n";
        return;
    }

    if (history.isEmpty()) {
        cout << "Claim history is empty.\n";
        return;
    }

    cout << "\n========== Claim History ==========\n";

    for (int i = 0; i < history.size(); i++) {
        const ClaimRecord& record = history.get(i);

        cout << "\nRequest ID: " << record.requestId << "\n";
        cout << "Shelter ID: " << record.shelterId << "\n";
        cout << "Requested quantity: " << record.requestedQuantity << "\n";
        cout << "Fulfilled quantity: " << record.fulfilledQuantity << "\n";
        cout << "Status: " << record.status << "\n";
        cout << "Processed time: " << record.processedTime << "\n";
    }
}
int main() {
    CustomArray<FoodBatch> inventory;
    CustomArray<Shelter> shelters;
    CustomArray<ClaimRequest> claims;

    const string filename = "data/inventory.csv";
    error_code ec;

    filesystem::create_directories("data", ec);

    if (ec) {
        cout << "Could not create the data folder.\n";
        return 1;
    }

    bool fileExists = filesystem::exists(filename, ec);

    if (ec) {
        cout << "Could not check the inventory file.\n";
        return 1;
    }

    if (fileExists) {
        if (!Persistence::loadInventory(filename, inventory)) {
            cout << "Could not load inventory. Check the CSV file.\n";
            return 1;
        }

        cout << "Inventory loaded successfully!\n";
    }
    const string shelterFile = "data/shelters.csv";

bool shelterFileExists = filesystem::exists(shelterFile, ec);

if (ec) {
    cout << "Could not check shelter file.\n";
    return 1;
}

if (shelterFileExists) {
    if (!Persistence::loadShelters(shelterFile, shelters)) {
        cout << "Could not load shelters.\n";
        return 1;
    }

    cout << "Shelters loaded successfully!\n";
}
const string claimsFile = "data/pending_claims.csv";

bool claimsFileExists = filesystem::exists(claimsFile, ec);

if (ec) {
    cout << "Could not check pending claims file.\n";
    return 1;
}

if (claimsFileExists) {
    if (!Persistence::loadPendingClaims(claimsFile, claims)) {
        cout << "Could not load pending claims.\n";
        return 1;
    }

    cout << "Pending claims loaded successfully!\n";
}

    try {
        bool running = true;

        while (running) {
            displayMenu();
            int choice = readNumber("Enter your choice: ", 0, 9);

            switch (choice) {
                case 1:
                    registerBatch(inventory);
                    break;
                case 2:
                    viewInventory(inventory);
                    break;
                case 3:
                    searchBatch(inventory);
                    break;

                case 4:
                    filterByCategory(inventory);
                    break;
                case 5:
                    registerShelter(shelters);
                    break;
                case 6:
                    submitRequest(shelters, claims);
                    break;
                case 8:
                    viewClaimHistory();
                    break;
                case 0:
                    running = false;
                    break;
                default:
                    cout << "This option is coming soon.\n";
            }
        }
    } catch (const runtime_error&) {
        cout << "\nInput closed.\n";
    }

    if (!Persistence::saveInventory(filename, inventory)) {
        cout << "Error saving inventory.\n";
        return 1;
    }
    if (!Persistence::saveShelters(shelterFile, shelters)) {
    cout << "Error saving shelters.\n";
    return 1;
}

cout << "Shelters saved successfully!\n";
if (!Persistence::savePendingClaims(claimsFile, claims)) {
    cout << "Error saving pending claims.\n";
    return 1;
}

cout << "Pending claims saved successfully!\n";

    cout << "Inventory saved. Goodbye!\n";
    return 0;
}