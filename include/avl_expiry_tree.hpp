#ifndef PANTRYLINK_AVL_EXPIRY_TREE_HPP
#define PANTRYLINK_AVL_EXPIRY_TREE_HPP

#include "models.hpp"

/**
 * @brief Node structure for the AVL Expiry Tree.
 *
 * Ordering rules (composite key):
 * - Primary key: batch->expiryKey (ascending: earlier expiry comes first).
 * - Secondary key: batch->batchId (ascending: allows batches with identical
 *   expiry dates to coexist deterministically).
 *
 * Height convention:
 * - A null pointer represents height 0.
 * - A newly created leaf node has height 1.
 *
 * Memory ownership:
 * - AVLExpiryTree owns all AVLNode objects and frees them on removal or
 *   tree destruction.
 * - AVLExpiryTree does NOT own the pointed-to FoodBatch object. Deleting an
 *   AVLNode must never delete batch, because other modules (such as the BST)
 *   may still reference the same FoodBatch instance.
 */
struct AVLNode {
    FoodBatch* batch;
    AVLNode* left;
    AVLNode* right;
    int height;

    /**
     * @brief Constructs a leaf AVLNode wrapping a non-owning FoodBatch pointer.
     * @param batchPtr Pointer to an externally owned FoodBatch object.
     */
    explicit AVLNode(FoodBatch* batchPtr)
        : batch(batchPtr), left(nullptr), right(nullptr), height(1) {}
};

#endif // PANTRYLINK_AVL_EXPIRY_TREE_HPP
