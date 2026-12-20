#include <cassert>
#include <iostream>
#include "claim_queue.hpp"

int main() {
    std::cout << "Running procedural ClaimQueue tests...\n";

    CustomArray<Shelter> shelters;
    shelters.pushBack(Shelter{101, "Hope Shelter", "Bole", "0911000001"});
    shelters.pushBack(Shelter{102, "Sunrise Food Bank", "Piassa", "0911000002"});

    ClaimQueue queue;
    initQueue(&queue);

    assert(isQueueEmpty(&queue));
    assert(getQueueSize(&queue) == 0);

    ClaimRequest out{};
    assert(!peekRequest(&queue, &out));
    assert(!dequeueRequest(&queue, &out));

    std::string err;
    ClaimRequest req1 = createCategoryRequest(1, 101, "Dairy", 10, "2026-12-20 09:00");
    ClaimRequest req2 = createItemRequest(2, 102, "Bread Loaf", 5, "2026-12-20 09:15");
    ClaimRequest badShelter = createCategoryRequest(3, 999, "Produce", 4, "2026-12-20 09:20");
    ClaimRequest badQty = createItemRequest(4, 101, "Milk", 0, "2026-12-20 09:25");
    ClaimRequest badCategory = createCategoryRequest(5, 101, "", 3, "2026-12-20 09:30");

    assert(isRequestValid(req1, shelters, &err));
    assert(isRequestValid(req2, shelters, &err));
    assert(!isRequestValid(badShelter, shelters, &err));
    assert(!isRequestValid(badQty, shelters, &err));
    assert(!isRequestValid(badCategory, shelters, &err));

    enqueueRequest(&queue, req1);
    enqueueRequest(&queue, req2);
    assert(!isQueueEmpty(&queue));
    assert(getQueueSize(&queue) == 2);

    displayQueue(&queue);

    assert(peekRequest(&queue, &out));
    assert(out.requestId == 1);

    assert(dequeueRequest(&queue, &out));
    assert(out.requestId == 1);
    assert(out.requestType == BY_CATEGORY);
    assert(getQueueSize(&queue) == 1);

    assert(dequeueRequest(&queue, &out));
    assert(out.requestId == 2);
    assert(out.requestType == BY_ITEM);
    assert(isQueueEmpty(&queue));
    assert(getQueueSize(&queue) == 0);

    enqueueRequest(&queue, req1);
    enqueueRequest(&queue, req2);
    clearQueue(&queue);
    assert(isQueueEmpty(&queue));
    assert(getQueueSize(&queue) == 0);
    assert(!dequeueRequest(&queue, &out));

    std::cout << "All procedural ClaimQueue tests passed!\n";
    return 0;
}
EOF
