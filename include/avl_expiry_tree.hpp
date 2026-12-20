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
    explicit AVLNode(FoodBatch* batchPtr) noexcept
        : batch(batchPtr), left(nullptr), right(nullptr), height(1) {}
};

/**
 * @brief Self-balancing AVL Tree organizing FoodBatch pointers by expiry date
 *        to support FEFO (First Expired, First Out) allocation in PantryLink.
 *
 * All tree nodes are ordered by the composite key (expiryKey, batchId).
 * Nodes are owned and freed by this class, while FoodBatch objects are owned
 * externally and never deleted by AVLExpiryTree.
 */
class AVLExpiryTree {
private:
    AVLNode* root;
    int nodeCount;

    // --- Memory cleanup helper ---
    /**
     * @brief Recursively deletes all AVLNode objects in post-order.
     * @param node Subtree root to destroy (does not delete node->batch).
     */
    void destroyTree(AVLNode* node);

    // --- Height, balance, and rotation helpers (Stage 2) ---
    /**
     * @brief Safely retrieves the height of a node (0 for nullptr).
     */
    int getHeight(const AVLNode* node) const noexcept;

    /**
     * @brief Computes balance factor as getHeight(left) - getHeight(right).
     */
    int getBalanceFactor(const AVLNode* node) const noexcept;

    /**
     * @brief Recomputes and stores node->height from its children.
     */
    void updateHeight(AVLNode* node) noexcept;

    /**
     * @brief Returns the greater of two integers without <algorithm>.
     */
    static int maxValue(int a, int b) noexcept;

    /**
     * @brief Performs a single left rotation around node (handles RR imbalance).
     * @return New subtree root after rotation.
     */
    AVLNode* rotateLeft(AVLNode* node);

    /**
     * @brief Performs a single right rotation around node (handles LL imbalance).
     * @return New subtree root after rotation.
     */
    AVLNode* rotateRight(AVLNode* node);

    /**
     * @brief Performs a Left-Right double rotation around node (handles LR imbalance).
     * @return New subtree root after rotation.
     */
    AVLNode* rotateLeftRight(AVLNode* node);

    /**
     * @brief Performs a Right-Left double rotation around node (handles RL imbalance).
     * @return New subtree root after rotation.
     */
    AVLNode* rotateRightLeft(AVLNode* node);

    /**
     * @brief Updates node height and applies LL, RR, LR, or RL rotation if needed.
     * @return New subtree root after balancing.
     */
    AVLNode* rebalanceNode(AVLNode* node);

    // --- Composite-key comparison ---
    /**
     * @brief Compares two composite keys (expiryKey, batchId) without overflow.
     * @return -1 if A < B, 0 if A == B, +1 if A > B.
     */
    static int compareKeys(int expiryKeyA, int batchIdA,
                           int expiryKeyB, int batchIdB) noexcept;

    // --- Recursive operation helpers (Stages 3 & 4) ---
    /**
     * @brief Recursively inserts a FoodBatch* and rebalances on the way up.
     */
    AVLNode* insertNode(AVLNode* node, FoodBatch* batch, bool& inserted);

    /**
     * @brief Recursively searches for a node matching (expiryKey, batchId).
     */
    const AVLNode* searchNode(const AVLNode* node, int expiryKey, int batchId) const;

    /**
     * @brief Recursively removes the node matching (expiryKey, batchId)
     *        and rebalances on the way up.
     */
    AVLNode* removeNode(AVLNode* node, int expiryKey, int batchId, bool& removed);

    /**
     * @brief Finds the node with the smallest composite key in a subtree.
     */
    const AVLNode* findMinNode(const AVLNode* node) const noexcept;

    /**
     * @brief Populates outBatches in ascending (expiryKey, batchId) order.
     */
    void inorderHelper(const AVLNode* node, FoodBatch** outBatches,
                       int maxCapacity, int& count) const;

    /**
     * @brief Prints stored batches in ascending expiry order to std::cout.
     */
    void printInorderHelper(const AVLNode* node) const;

public:
    /**
     * @brief Constructs an empty AVLExpiryTree.
     */
    AVLExpiryTree() noexcept;

    /**
     * @brief Destroys all AVLNode objects without deleting FoodBatch objects.
     */
    ~AVLExpiryTree();

    // Prevent shallow copies of raw AVLNode pointers.
    AVLExpiryTree(const AVLExpiryTree&) = delete;
    AVLExpiryTree& operator=(const AVLExpiryTree&) = delete;

    /**
     * @brief Inserts a non-null FoodBatch pointer into the AVL tree.
     * @param batch Pointer to an externally managed FoodBatch (must remain valid
     *              while stored in the tree; not copied or owned).
     * @return true if inserted, false if batch is nullptr or duplicate (expiryKey, batchId).
     * @complexity O(log n) time, O(log n) stack space.
     */
    bool insertBatch(FoodBatch* batch);

    /**
     * @brief Searches for a batch by its composite key (expiryKey, batchId).
     * @return Original FoodBatch* if found, or nullptr if empty/not present.
     * @complexity O(log n) time, O(log n) stack space.
     */
    FoodBatch* searchBatch(int expiryKey, int batchId) const;

    /**
     * @brief Removes the AVLNode matching (expiryKey, batchId) without
     *        deleting the underlying FoodBatch object.
     * @return true if a matching node was removed, false if empty/not found.
     * @complexity O(log n) time, O(log n) stack space.
     */
    bool removeBatch(int expiryKey, int batchId);

    /**
     * @brief Returns the FoodBatch with the earliest expiry (minimum composite key).
     * @return Original FoodBatch* or nullptr if the tree is empty.
     * @complexity O(log n) time, O(1) extra space.
     */
    FoodBatch* getEarliestExpiry() const noexcept;

    /**
     * @brief Copies FoodBatch pointers into outBatches in ascending expiry order.
     * @param outBatches Caller-allocated array of FoodBatch*.
     * @param maxCapacity Maximum number of pointers outBatches can hold.
     * @return Number of pointers written (0 if outBatches is nullptr, maxCapacity <= 0, or empty).
     * @complexity O(n) time (stops early at maxCapacity), O(log n) stack space.
     */
    int inorderTraversal(FoodBatch** outBatches, int maxCapacity) const;

    /**
     * @brief Prints all batches in ascending expiry order to standard output.
     * @complexity O(n) time, O(log n) stack space.
     */
    void printInorder() const;

    /**
     * @brief Removes and deletes all AVLNode objects without freeing FoodBatch objects.
     * @complexity O(n) time, O(log n) stack space.
     */
    void clear();

    /**
     * @brief Checks whether the tree contains zero nodes.
     * @complexity O(1) time and space.
     */
    bool isEmpty() const noexcept;

    /**
     * @brief Returns the number of nodes currently stored in the tree.
     * @complexity O(1) time and space.
     */
    int getSize() const noexcept;
};

#endif // PANTRYLINK_AVL_EXPIRY_TREE_HPP
