
#ifndef MODELS_HPP
#define MODELS_HPP

#include <string>

struct FoodBatch {
    int batchId;
    std::string itemName;
    std::string category;
    int totalQuantity;
    int claimedQuantity;
    std::string expiryDate;
    int expiryKey;
};

struct Shelter {
    int shelterId;
    std::string shelterName;
    std::string location;
    std::string contact;
};

enum RequestType {
    BY_CATEGORY,
    BY_ITEM
};

struct ClaimRequest {
    int requestId;
    int shelterId;
    RequestType requestType;
    std::string requestedCategory;
    std::string requestedItem;
    int requestedQuantity;
    std::string requestTime;
};

struct ClaimRecord {
    int requestId;
    int shelterId;
    int requestedQuantity;
    int fulfilledQuantity;
    std::string status;
    std::string processedTime;
};

struct AllocationRecord {
    int requestId;
    int batchId;
    int allocatedQuantity;
};

#endif
