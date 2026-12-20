#ifndef PANTRYLINK_MODELS_HPP
#define PANTRYLINK_MODELS_HPP

#include <string>

/**
 * @brief Provisional shared FoodBatch model for PantryLink.
 *
 * Represents a surplus food batch registered by a grocery store.
 * This provisional definition will be reconciled with Member 1's
 * official shared models.hpp once available.
 *
 * Ownership note:
 * FoodBatch instances are shared across data structures (e.g., BST and AVL).
 * The AVL Expiry Tree stores FoodBatch* pointers and does not own them.
 */
struct FoodBatch {
    int batchId;
    std::string itemName;
    std::string category;
    int totalQuantity;
    int claimedQuantity;
    std::string expiryDate;
    int expiryKey;
};

#endif // PANTRYLINK_MODELS_HPP
