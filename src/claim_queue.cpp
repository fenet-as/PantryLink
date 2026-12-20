#include "claim_queue.hpp"
#include <iostream>

void initQueue(ClaimQueue* queue) {
    if (!queue) return;
    queue->front = nullptr;
    queue->rear = nullptr;
    queue->count = 0;
}

bool isQueueEmpty(const ClaimQueue* queue) {
    return !queue || queue->front == nullptr;
}

int getQueueSize(const ClaimQueue* queue) {
    return queue ? queue->count : 0;
}

void enqueueRequest(ClaimQueue* queue, const ClaimRequest& request) {
    if (!queue) return;

    QueueNode* newNode = new QueueNode{request, nullptr};
    if (isQueueEmpty(queue)) {
        queue->front = newNode;
        queue->rear = newNode;
    } else {
        queue->rear->next = newNode;
        queue->rear = newNode;
    }
    ++queue->count;
}

bool dequeueRequest(ClaimQueue* queue, ClaimRequest* outRequest) {
    if (isQueueEmpty(queue)) {
        return false;
    }

    QueueNode* temp = queue->front;
    if (outRequest) {
        *outRequest = temp->data;
    }

    queue->front = queue->front->next;
    if (queue->front == nullptr) {
        queue->rear = nullptr;
    }

    delete temp;
    --queue->count;
    return true;
}

bool peekRequest(const ClaimQueue* queue, ClaimRequest* outRequest) {
    if (isQueueEmpty(queue) || !outRequest) {
        return false;
    }
    *outRequest = queue->front->data;
    return true;
}

void displayQueue(const ClaimQueue* queue) {
    if (isQueueEmpty(queue)) {
        std::cout << "[ClaimQueue] No pending requests.\n";
        return;
    }

    std::cout << "\n=== Pending Shelter Requests (FIFO Order) ===\n";
    QueueNode* current = queue->front;
    int position = 1;

    while (current != nullptr) {
        const ClaimRequest& req = current->data;
        std::cout << position << ". Request ID: " << req.requestId
                  << " | Shelter ID: " << req.shelterId
                  << " | Qty: " << req.requestedQuantity
                  << " | Type: " << (req.requestType == BY_CATEGORY ? "CATEGORY" : "ITEM")
                  << " | Target: "
                  << (req.requestType == BY_CATEGORY ? req.requestedCategory : req.requestedItem)
                  << " | Time: " << req.requestTime << "\n";
        current = current->next;
        ++position;
    }
    std::cout << "=============================================\n";
}

void clearQueue(ClaimQueue* queue) {
    if (!queue) return;

    while (queue->front != nullptr) {
        QueueNode* temp = queue->front;
        queue->front = queue->front->next;
        delete temp;
    }
    queue->rear = nullptr;
    queue->count = 0;
}

bool isShelterValid(int shelterId, const CustomArray<Shelter>& shelters) {
    if (shelterId <= 0) {
        return false;
    }

    for (int i = 0; i < shelters.size(); ++i) {
        if (shelters.get(i).shelterId == shelterId) {
            return true;
        }
    }
    return false;
}

bool isRequestValid(
    const ClaimRequest& request,
    const CustomArray<Shelter>& shelters,
    std::string* errorMessage
) {
    if (request.requestId <= 0) {
        if (errorMessage) *errorMessage = "Request ID must be a positive integer.";
        return false;
    }
    if (!isShelterValid(request.shelterId, shelters)) {
        if (errorMessage) *errorMessage = "Shelter ID does not exist in registered shelters.";
        return false;
    }
    if (request.requestedQuantity <= 0) {
        if (errorMessage) *errorMessage = "Requested quantity must be greater than zero.";
        return false;
    }
    if (request.requestType == BY_CATEGORY) {
        if (request.requestedCategory.empty()) {
            if (errorMessage) *errorMessage = "Requested category cannot be empty for category-based requests.";
            return false;
        }
    } else if (request.requestType == BY_ITEM) {
        if (request.requestedItem.empty()) {
            if (errorMessage) *errorMessage = "Requested item name cannot be empty for item-based requests.";
            return false;
        }
    } else {
        if (errorMessage) *errorMessage = "Invalid request type.";
        return false;
    }
    if (request.requestTime.empty()) {
        if (errorMessage) *errorMessage = "Request timestamp cannot be empty.";
        return false;
    }

    if (errorMessage) *errorMessage = "";
    return true;
}

ClaimRequest createCategoryRequest(
    int requestId,
    int shelterId,
    const std::string& category,
    int quantity,
    const std::string& requestTime
) {
    ClaimRequest req{};
    req.requestId = requestId;
    req.shelterId = shelterId;
    req.requestType = BY_CATEGORY;
    req.requestedCategory = category;
    req.requestedItem = "";
    req.requestedQuantity = quantity;
    req.requestTime = requestTime;
    return req;
}

ClaimRequest createItemRequest(
    int requestId,
    int shelterId,
    const std::string& itemName,
    int quantity,
    const std::string& requestTime
) {
    ClaimRequest req{};
    req.requestId = requestId;
    req.shelterId = shelterId;
    req.requestType = BY_ITEM;
    req.requestedCategory = "";
    req.requestedItem = itemName;
    req.requestedQuantity = quantity;
    req.requestTime = requestTime;
    return req;
}
EOF
