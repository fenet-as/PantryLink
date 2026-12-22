#include "persistence.hpp"
#include <fstream>
#include <sstream>
#include <string>

using namespace std;

namespace {

// Escape commas and quotation marks in CSV fields.
string escapeCSV(const string& value) {
    string result = "\"";

    for (char ch : value) {
        if (ch == '"') {
            result += "\"\"";
        } else {
            result += ch;
        }
    }

    return result + "\"";
}

// Read one CSV row, including quoted fields.
bool parseCSV(const string& line,
              CustomArray<string>& fields) {
    fields.clear();
    string field;
    bool quoted = false;

    for (size_t i = 0; i < line.size(); ++i) {
        char ch = line[i];

        if (ch == '"') {
            if (quoted && i + 1 < line.size() &&
                line[i + 1] == '"') {
                field += '"';
                ++i;
            } else {
                quoted = !quoted;
            }
        } else if (ch == ',' && !quoted) {
            fields.pushBack(field);
            field.clear();
        } else {
            field += ch;
        }
    }

    if (quoted) {
        return false;
    }

    if (!field.empty() && field.back() == '\r') {
        field.pop_back();
    }

    fields.pushBack(field);
    return true;
}

bool parseInt(const string& text, int& result) {
    try {
        size_t used = 0;
        result = stoi(text, &used);
        return used == text.size();
    } catch (...) {
        return false;
    }
}

}

bool Persistence::saveInventory(
    const string& filename,
    const CustomArray<FoodBatch>& inventory) {

    ofstream file(filename);
    if (!file) return false;

    file << "batchId,itemName,category,totalQuantity,"
            "claimedQuantity,expiryDate,expiryKey\n";

    for (int i = 0; i < inventory.size(); ++i) {
        const FoodBatch& batch = inventory.get(i);

        file << batch.batchId << ','
             << escapeCSV(batch.itemName) << ','
             << escapeCSV(batch.category) << ','
             << batch.totalQuantity << ','
             << batch.claimedQuantity << ','
             << escapeCSV(batch.expiryDate) << ','
             << batch.expiryKey << '\n';
    }

    file.close();
    return !file.fail();
}

bool Persistence::loadInventory(
    const string& filename,
    CustomArray<FoodBatch>& inventory) {

    ifstream file(filename);
    if (!file) return false;

    string line;
    CustomArray<FoodBatch> loaded;
    CustomArray<string> fields;

    if (!getline(file, line)) return false;

    while (getline(file, line)) {
        if (line.empty() || line == "\r") continue;

        if (!parseCSV(line, fields) || fields.size() != 7)
            return false;

        FoodBatch batch{};

        if (!parseInt(fields.get(0), batch.batchId) ||
            !parseInt(fields.get(3), batch.totalQuantity) ||
            !parseInt(fields.get(4), batch.claimedQuantity) ||
            !parseInt(fields.get(6), batch.expiryKey))
            return false;

        if (batch.totalQuantity < 0 ||
            batch.claimedQuantity < 0 ||
            batch.claimedQuantity > batch.totalQuantity)
            return false;

        batch.itemName = fields.get(1);
        batch.category = fields.get(2);
        batch.expiryDate = fields.get(5);

        loaded.pushBack(batch);
    }

    if (file.bad()) return false;

    inventory = loaded;
    return true;
}

bool Persistence::saveShelters(
    const string& filename,
    const CustomArray<Shelter>& shelters) {

    ofstream file(filename);
    if (!file) return false;

    file << "shelterId,shelterName,location,contact\n";

    for (int i = 0; i < shelters.size(); ++i) {
        const Shelter& shelter = shelters.get(i);

        file << shelter.shelterId << ','
             << escapeCSV(shelter.shelterName) << ','
             << escapeCSV(shelter.location) << ','
             << escapeCSV(shelter.contact) << '\n';
    }

    file.close();
    return !file.fail();
}

bool Persistence::loadShelters(
    const string& filename,
    CustomArray<Shelter>& shelters) {

    ifstream file(filename);
    if (!file) return false;

    string line;
    CustomArray<Shelter> loaded;
    CustomArray<string> fields;

    if (!getline(file, line)) return false;

    while (getline(file, line)) {
        if (line.empty() || line == "\r") continue;

        if (!parseCSV(line, fields) || fields.size() != 4)
            return false;

        Shelter shelter{};

        if (!parseInt(fields.get(0), shelter.shelterId))
            return false;

        shelter.shelterName = fields.get(1);
        shelter.location = fields.get(2);
        shelter.contact = fields.get(3);

        loaded.pushBack(shelter);
    }

    if (file.bad()) return false;

    shelters = loaded;
    return true;
}
bool Persistence::savePendingClaims(
    const string& filename,
    const CustomArray<ClaimRequest>& claims) {

    ofstream file(filename);
    if (!file) return false;

    file << "requestId,shelterId,requestType,"
            "requestedCategory,requestedItem,"
            "requestedQuantity,requestTime\n";

    for (int i = 0; i < claims.size(); ++i) {
        const ClaimRequest& claim = claims.get(i);

        file << claim.requestId << ','
             << claim.shelterId << ','
             << static_cast<int>(claim.requestType) << ','
             << escapeCSV(claim.requestedCategory) << ','
             << escapeCSV(claim.requestedItem) << ','
             << claim.requestedQuantity << ','
             << escapeCSV(claim.requestTime) << '\n';
    }

    file.close();
    return !file.fail();
}

bool Persistence::loadPendingClaims(
    const string& filename,
    CustomArray<ClaimRequest>& claims) {

    ifstream file(filename);
    if (!file) return false;

    string line;
    CustomArray<ClaimRequest> loaded;
    CustomArray<string> fields;

    if (!getline(file, line)) return false;

    while (getline(file, line)) {
        if (line.empty() || line == "\r") continue;

        if (!parseCSV(line, fields) || fields.size() != 7)
            return false;

        ClaimRequest claim{};
        int type = 0;

        if (!parseInt(fields.get(0), claim.requestId) ||
            !parseInt(fields.get(1), claim.shelterId) ||
            !parseInt(fields.get(2), type) ||
            !parseInt(fields.get(5), claim.requestedQuantity))
            return false;

        if ((type != BY_CATEGORY && type != BY_ITEM) ||
            claim.requestedQuantity <= 0)
            return false;

        claim.requestType = static_cast<RequestType>(type);
        claim.requestedCategory = fields.get(3);
        claim.requestedItem = fields.get(4);
        claim.requestTime = fields.get(6);

        loaded.pushBack(claim);
    }

    if (file.bad()) return false;

    claims = loaded;
    return true;
}
bool Persistence::saveClaimHistory(
    const string& filename,
    const CustomArray<ClaimRecord>& records) {

    ofstream file(filename);
    if (!file) return false;

    file << "requestId,shelterId,requestedQuantity,"
            "fulfilledQuantity,status,processedTime\n";

    for (int i = 0; i < records.size(); ++i) {
        const ClaimRecord& record = records.get(i);

        file << record.requestId << ','
             << record.shelterId << ','
             << record.requestedQuantity << ','
             << record.fulfilledQuantity << ','
             << escapeCSV(record.status) << ','
             << escapeCSV(record.processedTime) << '\n';
    }

    file.close();
    return !file.fail();
}

bool Persistence::loadClaimHistory(
    const string& filename,
    CustomArray<ClaimRecord>& records) {

    ifstream file(filename);
    if (!file) return false;

    string line;
    CustomArray<ClaimRecord> loaded;
    CustomArray<string> fields;

    if (!getline(file, line)) return false;

    while (getline(file, line)) {
        if (line.empty() || line == "\r") continue;

        if (!parseCSV(line, fields) || fields.size() != 6)
            return false;

        ClaimRecord record{};

        if (!parseInt(fields.get(0), record.requestId) ||
            !parseInt(fields.get(1), record.shelterId) ||
            !parseInt(fields.get(2), record.requestedQuantity) ||
            !parseInt(fields.get(3), record.fulfilledQuantity))
            return false;

        if (record.requestedQuantity <= 0 ||
            record.fulfilledQuantity < 0 ||
            record.fulfilledQuantity > record.requestedQuantity)
            return false;

        record.status = fields.get(4);
        record.processedTime = fields.get(5);

        loaded.pushBack(record);
    }

    if (file.bad()) return false;

    records = loaded;
    return true;
}

bool Persistence::saveAllocations(
    const string& filename,
    const CustomArray<AllocationRecord>& records) {

    ofstream file(filename);
    if (!file) return false;

    file << "requestId,batchId,allocatedQuantity\n";

    for (int i = 0; i < records.size(); ++i) {
        const AllocationRecord& record = records.get(i);

        file << record.requestId << ','
             << record.batchId << ','
             << record.allocatedQuantity << '\n';
    }

    file.close();
    return !file.fail();
}

bool Persistence::loadAllocations(
    const string& filename,
    CustomArray<AllocationRecord>& records) {

    ifstream file(filename);
    if (!file) return false;

    string line;
    CustomArray<AllocationRecord> loaded;
    CustomArray<string> fields;

    if (!getline(file, line)) return false;

    while (getline(file, line)) {
        if (line.empty() || line == "\r") continue;

        if (!parseCSV(line, fields) || fields.size() != 3)
            return false;

        AllocationRecord record{};

        if (!parseInt(fields.get(0), record.requestId) ||
            !parseInt(fields.get(1), record.batchId) ||
            !parseInt(fields.get(2), record.allocatedQuantity))
            return false;

        if (record.allocatedQuantity <= 0)
            return false;

        loaded.pushBack(record);
    }

    if (file.bad()) return false;

    records = loaded;
    return true;
}