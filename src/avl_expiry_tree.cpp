#include "avl_expiry_tree.hpp"

// ============================================================================
// Construction, Destruction, and Cleanup (Stage 1 Foundation)
// ============================================================================

AVLExpiryTree::AVLExpiryTree() : root(nullptr), nodeCount(0) {}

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
    delete node;
}
