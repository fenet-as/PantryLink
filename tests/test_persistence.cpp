#include <cassert>
#include <iostream>
#include "persistence.hpp"

using namespace std;

int main() {
    CustomArray<FoodBatch> inventory;
    FoodBatch batch{
        1, "Apple", "Fruit", 100, 20, "2027-01-15", 20270115
    };
    inventory.pushBack(batch);

    assert(Persistence::saveInventory("data/test_inventory.csv", inventory));

    CustomArray<FoodBatch> loaded;
    assert(Persistence::loadInventory("data/test_inventory.csv", loaded));
    assert(loaded.size() == 1);
    assert(loaded.get(0).itemName == "Apple");
    assert(loaded.get(0).totalQuantity == 100);

    cout << "Inventory CSV test passed!\n";

    CustomArray<Shelter> shelters;
    shelters.pushBack(Shelter{1, "Hope Shelter", "City Center", "123456789"});

    assert(Persistence::saveShelters("data/test_shelters.csv", shelters));

    CustomArray<Shelter> loadedShelters;
    assert(Persistence::loadShelters("data/test_shelters.csv", loadedShelters));
    assert(loadedShelters.size() == 1);
    assert(loadedShelters.get(0).shelterName == "Hope Shelter");

    cout << "Shelter CSV test passed!\n";
        CustomArray<ClaimRequest> claims;

    ClaimRequest request{
        1,
        1,
        BY_CATEGORY,
        "Fruit",
        "",
        25,
        "2027-01-10 10:30"
    };

    claims.pushBack(request);

    assert(Persistence::savePendingClaims(
        "data/test_pending_claims.csv", claims));

    CustomArray<ClaimRequest> loadedClaims;

    assert(Persistence::loadPendingClaims(
        "data/test_pending_claims.csv", loadedClaims));

    assert(loadedClaims.size() == 1);
    assert(loadedClaims.get(0).requestId == 1);
    assert(loadedClaims.get(0).requestType == BY_CATEGORY);
    assert(loadedClaims.get(0).requestedCategory == "Fruit");
    assert(loadedClaims.get(0).requestedQuantity == 25);

    cout << "Pending claims CSV test passed!\n";
        CustomArray<ClaimRecord> history;
    history.pushBack(ClaimRecord{
        1, 1, 25, 20, "PARTIAL", "2027-01-10 11:00"
    });

    assert(Persistence::saveClaimHistory("data/test_history.csv", history));

    CustomArray<ClaimRecord> loadedHistory;
    assert(Persistence::loadClaimHistory("data/test_history.csv", loadedHistory));
    assert(loadedHistory.size() == 1);
    assert(loadedHistory.get(0).fulfilledQuantity == 20);

    cout << "Claim history CSV test passed!\n";

    CustomArray<AllocationRecord> allocations;
    allocations.pushBack(AllocationRecord{1, 10, 20});

    assert(Persistence::saveAllocations("data/test_allocations.csv", allocations));

    CustomArray<AllocationRecord> loadedAllocations;
    assert(Persistence::loadAllocations(
        "data/test_allocations.csv", loadedAllocations));
    assert(loadedAllocations.size() == 1);
    assert(loadedAllocations.get(0).allocatedQuantity == 20);

    cout << "Allocation CSV test passed!\n";
        CustomArray<FoodBatch> expiredBatches;

    expiredBatches.pushBack(FoodBatch{
        2, "Milk", "Dairy", 30, 5, "2026-01-01", 20260101
    });

    assert(Persistence::saveInventory(
        "data/test_expired_batches.csv", expiredBatches));

    CustomArray<FoodBatch> loadedExpired;

    assert(Persistence::loadInventory(
        "data/test_expired_batches.csv", loadedExpired));

    assert(loadedExpired.size() == 1);
    assert(loadedExpired.get(0).batchId == 2);
    assert(loadedExpired.get(0).expiryKey == 20260101);

    cout << "Expired batches CSV test passed!\n";
    return 0;
}