#ifndef CLAIM_QUEUE_HPP
#define CLAIM_QUEUE_HPP

#include <string>
#include "models.hpp"
#include "custom_array.hpp"

struct QueueNode {
    ClaimRequest data;
    QueueNode* next;
};

struct ClaimQueue {
    QueueNode* front;
    QueueNode* rear;
    int count;
};

// Lifecycle & core FIFO operations
void initQueue(ClaimQueue* queue);
void clearQueue(ClaimQueue* queue);
void enqueueRequest(ClaimQueue* queue, const ClaimRequest& request);
bool dequeueRequest(ClaimQueue* queue, ClaimRequest* outRequest);
bool peekRequest(const ClaimQueue* queue, ClaimRequest* outRequest);
bool isQueueEmpty(const ClaimQueue* queue);
int getQueueSize(const ClaimQueue* queue);
void displayQueue(const ClaimQueue* queue);

// Shelter & request validation helpers
bool isShelterValid(int shelterId, const CustomArray<Shelter>& shelters);
bool isRequestValid(
    const ClaimRequest& request,
    const CustomArray<Shelter>& shelters,
    std::string* errorMessage
);

// Request preparation helpers
ClaimRequest createCategoryRequest(
    int requestId,
    int shelterId,
    const std::string& category,
    int quantity,
    const std::string& requestTime
);

ClaimRequest createItemRequest(
    int requestId,
    int shelterId,
    const std::string& itemName,
    int quantity,
    const std::string& requestTime
);

#endif // CLAIM_QUEUE_HPP
EOF
