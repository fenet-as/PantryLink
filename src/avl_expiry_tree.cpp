#include "avl_expiry_tree.hpp"

#include <iostream>

// ============================================================================
// Construction, Destruction, and Cleanup (Stage 1 Foundation)
// ============================================================================

AVLExpiryTree::AVLExpiryTree() noexcept : root(nullptr), nodeCount(0) {}

AVLExpiryTree::~AVLExpiryTree() {
    clear();
}

void AVLExpiryTree::clear() {
    destroyTree(root);
    root = nullptr;
    nodeCount = 0;
}

void AVLExpiryTree::destroyTree(AVLNode* node) {
    if (node == nullptr) {
        return;
    }

    // Post-order traversal: free children before freeing the parent node.
    destroyTree(node->left);
    destroyTree(node->right);

    // Ownership rule: AVLExpiryTree owns AVLNode objects, NOT FoodBatch objects.
    // Never delete node->batch here because other structures may still use it.
    node->batch = nullptr;
    node->left = nullptr;
    node->right = nullptr;
    delete node;
}

// ============================================================================
// Tree State Queries and Composite-Key Ordering (Stage 1 Foundation)
// ============================================================================

bool AVLExpiryTree::isEmpty() const noexcept {
    return root == nullptr;
}

int AVLExpiryTree::getSize() const noexcept {
    return nodeCount;
}

int AVLExpiryTree::compareKeys(int expiryKeyA, int batchIdA,
                               int expiryKeyB, int batchIdB) noexcept {
    // Primary key comparison: earlier expiryKey comes first.
    if (expiryKeyA < expiryKeyB) {
        return -1;
    }
    if (expiryKeyA > expiryKeyB) {
        return 1;
    }

    // Secondary key comparison: break expiry ties deterministically by batchId.
    if (batchIdA < batchIdB) {
        return -1;
    }
    if (batchIdA > batchIdB) {
        return 1;
    }

    return 0;
}

// ============================================================================
// Height and Balance Factor Helpers (Stage 2)
// ============================================================================

int AVLExpiryTree::maxValue(int a, int b) noexcept {
    return (a > b) ? a : b;
}

int AVLExpiryTree::getHeight(const AVLNode* node) const noexcept {
    if (node == nullptr) {
        return 0;
    }
    return node->height;
}

void AVLExpiryTree::updateHeight(AVLNode* node) noexcept {
    if (node == nullptr) {
        return;
    }
    node->height = 1 + maxValue(getHeight(node->left), getHeight(node->right));
}

int AVLExpiryTree::getBalanceFactor(const AVLNode* node) const noexcept {
    if (node == nullptr) {
        return 0;
    }
    return getHeight(node->left) - getHeight(node->right);
}

// ============================================================================
// AVL Rotations (Stage 2)
// ============================================================================

AVLNode* AVLExpiryTree::rotateRight(AVLNode* node) {
    if (node == nullptr || node->left == nullptr) {
        return node;
    }

    AVLNode* newRoot = node->left;
    AVLNode* transferSubtree = newRoot->right;

    // Promote newRoot and reattach transferSubtree as node's left child.
    newRoot->right = node;
    node->left = transferSubtree;

    // Bottom-up height update: child (node) must be updated before parent (newRoot).
    updateHeight(node);
    updateHeight(newRoot);

    return newRoot;
}

AVLNode* AVLExpiryTree::rotateLeft(AVLNode* node) {
    if (node == nullptr || node->right == nullptr) {
        return node;
    }

    AVLNode* newRoot = node->right;
    AVLNode* transferSubtree = newRoot->left;

    // Promote newRoot and reattach transferSubtree as node's right child.
    newRoot->left = node;
    node->right = transferSubtree;

    // Bottom-up height update: child (node) must be updated before parent (newRoot).
    updateHeight(node);
    updateHeight(newRoot);

    return newRoot;
}

AVLNode* AVLExpiryTree::rotateLeftRight(AVLNode* node) {
    if (node == nullptr || node->left == nullptr || node->left->right == nullptr) {
        return node;
    }

    // Step 1: Left-rotate the left child to convert LR into an LL shape.
    node->left = rotateLeft(node->left);
    // Step 2: Right-rotate node to restore AVL balance.
    return rotateRight(node);
}

AVLNode* AVLExpiryTree::rotateRightLeft(AVLNode* node) {
    if (node == nullptr || node->right == nullptr || node->right->left == nullptr) {
        return node;
    }

    // Step 1: Right-rotate the right child to convert RL into an RR shape.
    node->right = rotateRight(node->right);
    // Step 2: Left-rotate node to restore AVL balance.
    return rotateLeft(node);
}

AVLNode* AVLExpiryTree::rebalanceNode(AVLNode* node) {
    if (node == nullptr) {
        return nullptr;
    }

    // Recompute height from current children before evaluating balance factor.
    updateHeight(node);
    const int balance = getBalanceFactor(node);

    // Left-heavy subtree (balance > 1): LL or LR case.
    if (balance > 1) {
        if (getBalanceFactor(node->left) >= 0) {
            // LL case (also handles BF == 0 on left child during deletion).
            return rotateRight(node);
        }
        // LR case: left child is right-heavy (BF < 0).
        return rotateLeftRight(node);
    }

    // Right-heavy subtree (balance < -1): RR or RL case.
    if (balance < -1) {
        if (getBalanceFactor(node->right) <= 0) {
            // RR case (also handles BF == 0 on right child during deletion).
            return rotateLeft(node);
        }
        // RL case: right child is left-heavy (BF > 0).
        return rotateRightLeft(node);
    }

    return node;
}

// ============================================================================
// Insertion and Searching (Stage 3)
// ============================================================================

AVLNode* AVLExpiryTree::insertNode(AVLNode* node, FoodBatch* batch, bool& inserted) {
    if (batch == nullptr) {
        inserted = false;
        return node;
    }

    if (node == nullptr) {
        inserted = true;
        return new AVLNode(batch);
    }

    if (node->batch == nullptr) {
        inserted = false;
        return node;
    }

    const int cmp = compareKeys(batch->expiryKey, batch->batchId,
                                node->batch->expiryKey, node->batch->batchId);
    if (cmp < 0) {
        node->left = insertNode(node->left, batch, inserted);
    } else if (cmp > 0) {
        node->right = insertNode(node->right, batch, inserted);
    } else {
        // Duplicate composite key (expiryKey, batchId): reject without modifying tree.
        inserted = false;
        return node;
    }

    if (!inserted) {
        return node;
    }

    // Update height and restore AVL balance invariant on recursion unwind.
    return rebalanceNode(node);
}

bool AVLExpiryTree::insertBatch(FoodBatch* batch) {
    if (batch == nullptr) {
        return false;
    }

    bool inserted = false;
    root = insertNode(root, batch, inserted);
    if (inserted) {
        ++nodeCount;
    }
    return inserted;
}

const AVLNode* AVLExpiryTree::searchNode(const AVLNode* node, int expiryKey, int batchId) const {
    if (node == nullptr || node->batch == nullptr) {
        return nullptr;
    }

    const int cmp = compareKeys(expiryKey, batchId,
                                node->batch->expiryKey, node->batch->batchId);
    if (cmp == 0) {
        return node;
    }
    if (cmp < 0) {
        return searchNode(node->left, expiryKey, batchId);
    }
    return searchNode(node->right, expiryKey, batchId);
}

FoodBatch* AVLExpiryTree::searchBatch(int expiryKey, int batchId) const {
    const AVLNode* found = searchNode(root, expiryKey, batchId);
    if (found == nullptr) {
        return nullptr;
    }
    return found->batch;
}

// ============================================================================
// Deletion and FEFO Support (Stage 4)
// ============================================================================

const AVLNode* AVLExpiryTree::findMinNode(const AVLNode* node) const noexcept {
    if (node == nullptr) {
        return nullptr;
    }

    const AVLNode* current = node;
    while (current->left != nullptr) {
        current = current->left;
    }
    return current;
}

FoodBatch* AVLExpiryTree::getEarliestExpiry() const noexcept {
    const AVLNode* earliest = findMinNode(root);
    if (earliest == nullptr) {
        return nullptr;
    }
    return earliest->batch;
}

AVLNode* AVLExpiryTree::removeNode(AVLNode* node, int expiryKey, int batchId,
                                   bool& removed) {
    if (node == nullptr) {
        removed = false;
        return nullptr;
    }

    if (node->batch == nullptr) {
        removed = false;
        return node;
    }

    const int cmp = compareKeys(expiryKey, batchId,
                                node->batch->expiryKey, node->batch->batchId);
    if (cmp < 0) {
        node->left = removeNode(node->left, expiryKey, batchId, removed);
    } else if (cmp > 0) {
        node->right = removeNode(node->right, expiryKey, batchId, removed);
    } else {
        // Case 1 (leaf) and Case 2 (one child): promote non-null child or nullptr.
        if (node->left == nullptr || node->right == nullptr) {
            AVLNode* replacement = (node->left != nullptr) ? node->left : node->right;
            // Preserve the externally owned FoodBatch object; only free the AVLNode.
            node->batch = nullptr;
            node->left = nullptr;
            node->right = nullptr;
            delete node;
            removed = true;
            return replacement;
        }

        // Case 3 (two children): borrow the inorder successor's FoodBatch pointer
        // and remove the successor node from the right subtree.
        const AVLNode* successor = findMinNode(node->right);
        if (successor == nullptr || successor->batch == nullptr) {
            removed = false;
            return node;
        }
        node->batch = successor->batch;
        node->right = removeNode(node->right,
                                 successor->batch->expiryKey,
                                 successor->batch->batchId,
                                 removed);
    }

    if (!removed) {
        return node;
    }

    // Recompute height and rebalance on recursion unwind.
    return rebalanceNode(node);
}

bool AVLExpiryTree::removeBatch(int expiryKey, int batchId) {
    bool removed = false;
    root = removeNode(root, expiryKey, batchId, removed);
    if (removed) {
        --nodeCount;
    }
    return removed;
}

void AVLExpiryTree::inorderHelper(const AVLNode* node, FoodBatch** outBatches,
                                  int maxCapacity, int& count) const {
    if (node == nullptr || count >= maxCapacity) {
        return;
    }

    inorderHelper(node->left, outBatches, maxCapacity, count);

    if (count < maxCapacity && node->batch != nullptr) {
        outBatches[count] = node->batch;
        ++count;
    }

    inorderHelper(node->right, outBatches, maxCapacity, count);
}

int AVLExpiryTree::inorderTraversal(FoodBatch** outBatches, int maxCapacity) const {
    if (outBatches == nullptr || maxCapacity <= 0) {
        return 0;
    }

    int count = 0;
    inorderHelper(root, outBatches, maxCapacity, count);
    return count;
}

void AVLExpiryTree::printInorderHelper(const AVLNode* node) const {
    if (node == nullptr) {
        return;
    }

    printInorderHelper(node->left);

    if (node->batch != nullptr) {
        const int available = node->batch->totalQuantity - node->batch->claimedQuantity;
        std::cout << "[ID: " << node->batch->batchId
                  << " | Item: " << node->batch->itemName
                  << " | Category: " << node->batch->category
                  << " | Expiry: " << node->batch->expiryDate
                  << " (key=" << node->batch->expiryKey << ")"
                  << " | Available: " << available << "]\n";
    }

    printInorderHelper(node->right);
}

void AVLExpiryTree::printInorder() const {
    if (isEmpty()) {
        std::cout << "AVL Expiry Tree is empty.\n";
        return;
    }

    printInorderHelper(root);
}
