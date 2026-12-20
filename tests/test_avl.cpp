#include "avl_expiry_tree.hpp"
#include "models.hpp"

#include <cassert>
#include <iostream>
#include <string>

namespace {

FoodBatch makeBatch(int batchId,
                    const std::string& itemName,
                    const std::string& category,
                    int totalQty,
                    int claimedQty,
                    const std::string& expiryDate,
                    int expiryKey) {
    FoodBatch batch;
    batch.batchId = batchId;
    batch.itemName = itemName;
    batch.category = category;
    batch.totalQuantity = totalQty;
    batch.claimedQuantity = claimedQty;
    batch.expiryDate = expiryDate;
    batch.expiryKey = expiryKey;
    return batch;
}

bool isStrictlyAscending(FoodBatch* const* batches, int count) {
    for (int i = 1; i < count; ++i) {
        const FoodBatch* prev = batches[i - 1];
        const FoodBatch* curr = batches[i];
        if (prev->expiryKey > curr->expiryKey) {
            return false;
        }
        if (prev->expiryKey == curr->expiryKey && prev->batchId >= curr->batchId) {
            return false;
        }
    }
    return true;
}

void testEmptyTreeAndBoundaryCases() {
    AVLExpiryTree tree;
    assert(tree.isEmpty());
    assert(tree.getSize() == 0);
    assert(tree.getEarliestExpiry() == nullptr);
    assert(tree.searchBatch(20261225, 1) == nullptr);
    assert(!tree.removeBatch(20261225, 1));
    assert(!tree.insertBatch(nullptr));

    FoodBatch* out[4] = {nullptr, nullptr, nullptr, nullptr};
    assert(tree.inorderTraversal(nullptr, 4) == 0);
    assert(tree.inorderTraversal(out, 0) == 0);
    assert(tree.inorderTraversal(out, -3) == 0);
    assert(tree.inorderTraversal(out, 4) == 0);

    // Clearing and printing an empty tree must be safe no-ops.
    tree.clear();
    tree.printInorder();
    assert(tree.isEmpty());
    assert(tree.getSize() == 0);
}

void testSingleRotationsLLAndRR() {
    // LL rotation case: descending insertion 30 -> 20 -> 10
    {
        AVLExpiryTree llTree;
        FoodBatch b30 = makeBatch(3, "Milk", "Dairy", 10, 0, "2026-12-30", 20261230);
        FoodBatch b20 = makeBatch(2, "Bread", "Bakery", 15, 0, "2026-12-20", 20261220);
        FoodBatch b10 = makeBatch(1, "Yogurt", "Dairy", 8, 0, "2026-12-10", 20261210);

        assert(llTree.insertBatch(&b30));
        assert(llTree.insertBatch(&b20));
        assert(llTree.insertBatch(&b10));
        assert(llTree.getSize() == 3);
        assert(llTree.getEarliestExpiry() == &b10);

        FoodBatch* out[3] = {};
        assert(llTree.inorderTraversal(out, 3) == 3);
        assert(out[0] == &b10 && out[1] == &b20 && out[2] == &b30);
    }

    // RR rotation case: ascending insertion 10 -> 20 -> 30
    {
        AVLExpiryTree rrTree;
        FoodBatch b10 = makeBatch(1, "Yogurt", "Dairy", 8, 0, "2026-12-10", 20261210);
        FoodBatch b20 = makeBatch(2, "Bread", "Bakery", 15, 0, "2026-12-20", 20261220);
        FoodBatch b30 = makeBatch(3, "Milk", "Dairy", 10, 0, "2026-12-30", 20261230);

        assert(rrTree.insertBatch(&b10));
        assert(rrTree.insertBatch(&b20));
        assert(rrTree.insertBatch(&b30));
        assert(rrTree.getSize() == 3);
        assert(rrTree.getEarliestExpiry() == &b10);

        FoodBatch* out[3] = {};
        assert(rrTree.inorderTraversal(out, 3) == 3);
        assert(out[0] == &b10 && out[1] == &b20 && out[2] == &b30);
    }
}

void testDoubleRotationsLRAndRL() {
    // LR rotation case: 30 -> 10 -> 20
    {
        AVLExpiryTree lrTree;
        FoodBatch b30 = makeBatch(3, "Apples", "Produce", 20, 0, "2026-12-30", 20261230);
        FoodBatch b10 = makeBatch(1, "Berries", "Produce", 12, 0, "2026-12-10", 20261210);
        FoodBatch b20 = makeBatch(2, "Carrots", "Produce", 18, 0, "2026-12-20", 20261220);

        assert(lrTree.insertBatch(&b30));
        assert(lrTree.insertBatch(&b10));
        assert(lrTree.insertBatch(&b20));
        assert(lrTree.getSize() == 3);
        assert(lrTree.getEarliestExpiry() == &b10);

        FoodBatch* out[3] = {};
        assert(lrTree.inorderTraversal(out, 3) == 3);
        assert(out[0] == &b10 && out[1] == &b20 && out[2] == &b30);
    }

    // RL rotation case: 10 -> 30 -> 20
    {
        AVLExpiryTree rlTree;
        FoodBatch b10 = makeBatch(1, "Berries", "Produce", 12, 0, "2026-12-10", 20261210);
        FoodBatch b30 = makeBatch(3, "Apples", "Produce", 20, 0, "2026-12-30", 20261230);
        FoodBatch b20 = makeBatch(2, "Carrots", "Produce", 18, 0, "2026-12-20", 20261220);

        assert(rlTree.insertBatch(&b10));
        assert(rlTree.insertBatch(&b30));
        assert(rlTree.insertBatch(&b20));
        assert(rlTree.getSize() == 3);
        assert(rlTree.getEarliestExpiry() == &b10);

        FoodBatch* out[3] = {};
        assert(rlTree.inorderTraversal(out, 3) == 3);
        assert(out[0] == &b10 && out[1] == &b20 && out[2] == &b30);
    }
}

void testDuplicateExpiryDatesAndCompositeKeys() {
    AVLExpiryTree tree;
    FoodBatch b50 = makeBatch(50, "Rice", "Grains", 40, 0, "2026-12-25", 20261225);
    FoodBatch b10 = makeBatch(10, "Pasta", "Grains", 25, 0, "2026-12-25", 20261225);
    FoodBatch b40 = makeBatch(40, "Oats", "Grains", 30, 0, "2026-12-25", 20261225);
    FoodBatch b20 = makeBatch(20, "Flour", "Grains", 15, 0, "2026-12-25", 20261225);
    FoodBatch b30 = makeBatch(30, "Beans", "Grains", 22, 0, "2026-12-25", 20261225);

    assert(tree.insertBatch(&b50));
    assert(tree.insertBatch(&b10));
    assert(tree.insertBatch(&b40));
    assert(tree.insertBatch(&b20));
    assert(tree.insertBatch(&b30));
    assert(tree.getSize() == 5);
    assert(tree.getEarliestExpiry() == &b10);

    // Duplicate composite key (same expiryKey AND same batchId) must be rejected.
    FoodBatch duplicateKey = makeBatch(20, "Duplicate", "Grains", 99, 0, "2026-12-25", 20261225);
    assert(!tree.insertBatch(&b20));
    assert(!tree.insertBatch(&duplicateKey));
    assert(tree.getSize() == 5);
    assert(tree.searchBatch(20261225, 20) == &b20);

    FoodBatch* out[5] = {};
    assert(tree.inorderTraversal(out, 5) == 5);
    assert(out[0] == &b10);
    assert(out[1] == &b20);
    assert(out[2] == &b30);
    assert(out[3] == &b40);
    assert(out[4] == &b50);
}

void testSearchAndPointerIdentity() {
    AVLExpiryTree tree;
    FoodBatch b1 = makeBatch(101, "Milk", "Dairy", 10, 2, "2026-12-21", 20261221);
    FoodBatch b2 = makeBatch(102, "Cheese", "Dairy", 12, 0, "2026-12-24", 20261224);
    FoodBatch b3 = makeBatch(103, "Butter", "Dairy", 8, 1, "2026-12-22", 20261222);

    assert(tree.insertBatch(&b1));
    assert(tree.insertBatch(&b2));
    assert(tree.insertBatch(&b3));

    assert(tree.searchBatch(20261221, 101) == &b1);
    assert(tree.searchBatch(20261224, 102) == &b2);
    assert(tree.searchBatch(20261222, 103) == &b3);

    // Mismatched expiryKey or batchId must not match.
    assert(tree.searchBatch(20261221, 999) == nullptr);
    assert(tree.searchBatch(20261299, 101) == nullptr);

    // External mutation must be visible through stored FoodBatch* pointer.
    b1.claimedQuantity = 7;
    FoodBatch* fetched = tree.searchBatch(20261221, 101);
    assert(fetched == &b1);
    assert(fetched->claimedQuantity == 7);
    assert(tree.getEarliestExpiry()->claimedQuantity == 7);
}

void testDeletionAllCasesAndRebalancing() {
    // Case A: Root deletion with 0 children (last node), 1 child, and missing key
    {
        AVLExpiryTree tree;
        FoodBatch b1 = makeBatch(1, "Soup", "Canned", 10, 0, "2026-12-20", 20261220);
        FoodBatch b2 = makeBatch(2, "Corn", "Canned", 10, 0, "2026-12-25", 20261225);

        assert(tree.insertBatch(&b1));
        assert(!tree.removeBatch(20261220, 999));
        assert(tree.getSize() == 1);

        // Delete last node (root leaf)
        assert(tree.removeBatch(20261220, 1));
        assert(!tree.removeBatch(20261220, 1));
        assert(tree.isEmpty());
        assert(tree.getSize() == 0);
        assert(tree.getEarliestExpiry() == nullptr);

        // Root with one child
        assert(tree.insertBatch(&b1));
        assert(tree.insertBatch(&b2));
        assert(tree.removeBatch(20261220, 1));
        assert(tree.getSize() == 1);
        assert(tree.getEarliestExpiry() == &b2);
        assert(tree.searchBatch(20261225, 2) == &b2);
    }

    // Case B: Leaf, one-child, two-child root, and cascading deletion rebalance
    {
        AVLExpiryTree tree;
        FoodBatch b10 = makeBatch(1, "A", "Cat", 5, 0, "2026-12-10", 20261210);
        FoodBatch b20 = makeBatch(2, "B", "Cat", 5, 0, "2026-12-20", 20261220);
        FoodBatch b30 = makeBatch(3, "C", "Cat", 5, 0, "2026-12-30", 20261230);
        FoodBatch b40 = makeBatch(4, "D", "Cat", 5, 0, "2026-12-40", 20261240);
        FoodBatch b50 = makeBatch(5, "E", "Cat", 5, 0, "2026-12-50", 20261250);
        FoodBatch b60 = makeBatch(6, "F", "Cat", 5, 0, "2026-12-60", 20261260);
        FoodBatch b70 = makeBatch(7, "G", "Cat", 5, 0, "2026-12-70", 20261270);
        FoodBatch b25 = makeBatch(8, "H", "Cat", 5, 0, "2026-12-25", 20261225);

        assert(tree.insertBatch(&b40));
        assert(tree.insertBatch(&b20));
        assert(tree.insertBatch(&b60));
        assert(tree.insertBatch(&b10));
        assert(tree.insertBatch(&b30));
        assert(tree.insertBatch(&b50));
        assert(tree.insertBatch(&b70));
        assert(tree.insertBatch(&b25));
        assert(tree.getSize() == 8);

        // Two-child root deletion (40 replaced by successor 50)
        assert(tree.removeBatch(20261240, 4));
        assert(tree.searchBatch(20261240, 4) == nullptr);
        assert(tree.searchBatch(20261250, 5) == &b50);
        assert(tree.getSize() == 7);

        // Leaf deletion (10) -> forces rebalance/update
        assert(tree.removeBatch(20261210, 1));
        assert(tree.getEarliestExpiry() == &b20);

        // One-child deletion (30 has left child 25)
        assert(tree.removeBatch(20261230, 3));
        assert(tree.searchBatch(20261225, 8) == &b25);
        assert(tree.getSize() == 5);

        FoodBatch* out[5] = {};
        assert(tree.inorderTraversal(out, 5) == 5);
        assert(out[0] == &b20);
        assert(out[1] == &b25);
        assert(out[2] == &b50);
        assert(out[3] == &b60);
        assert(out[4] == &b70);
    }
}

void testFefoFlowAndPartialTraversal() {
    AVLExpiryTree tree;
    FoodBatch b1 = makeBatch(4, "Eggs", "Dairy", 12, 0, "2026-12-23", 20261223);
    FoodBatch b2 = makeBatch(2, "Milk", "Dairy", 10, 0, "2026-12-21", 20261221);
    FoodBatch b3 = makeBatch(1, "Cream", "Dairy", 6, 0, "2026-12-21", 20261221);
    FoodBatch b4 = makeBatch(5, "Cheese", "Dairy", 15, 0, "2026-12-29", 20261229);
    FoodBatch b5 = makeBatch(3, "Yogurt", "Dairy", 9, 0, "2026-12-22", 20261222);

    assert(tree.insertBatch(&b1));
    assert(tree.insertBatch(&b2));
    assert(tree.insertBatch(&b3));
    assert(tree.insertBatch(&b4));
    assert(tree.insertBatch(&b5));

    // Partial inorder buffer test
    FoodBatch* partial[3] = {};
    assert(tree.inorderTraversal(partial, 3) == 3);
    assert(partial[0] == &b3 && partial[1] == &b2 && partial[2] == &b5);

    tree.printInorder();

    // FEFO drain in strict ascending (expiryKey, batchId) order
    FoodBatch* expectedOrder[5] = {&b3, &b2, &b5, &b1, &b4};
    for (int i = 0; i < 5; ++i) {
        FoodBatch* earliest = tree.getEarliestExpiry();
        assert(earliest == expectedOrder[i]);
        assert(tree.removeBatch(earliest->expiryKey, earliest->batchId));
    }

    assert(tree.isEmpty());
    assert(tree.getEarliestExpiry() == nullptr);
}

void testMemoryOwnershipAndDestructor() {
    FoodBatch* heapBatchA = new FoodBatch(
        makeBatch(201, "Apples", "Produce", 30, 5, "2026-12-19", 20261219));
    FoodBatch* heapBatchB = new FoodBatch(
        makeBatch(202, "Oranges", "Produce", 25, 0, "2026-12-22", 20261222));
    FoodBatch* heapBatchC = new FoodBatch(
        makeBatch(203, "Pears", "Produce", 18, 2, "2026-12-24", 20261224));

    {
        AVLExpiryTree scopedTree;
        assert(scopedTree.insertBatch(heapBatchA));
        assert(scopedTree.insertBatch(heapBatchB));
        assert(scopedTree.insertBatch(heapBatchC));

        // Removing a node must not delete heapBatchB.
        assert(scopedTree.removeBatch(heapBatchB->expiryKey, heapBatchB->batchId));
        assert(heapBatchB->itemName == "Oranges");
        assert(heapBatchB->totalQuantity == 25);

        // Clearing and re-inserting must also preserve external FoodBatch objects.
        scopedTree.clear();
        assert(scopedTree.isEmpty());
        assert(scopedTree.insertBatch(heapBatchA));
        assert(scopedTree.insertBatch(heapBatchC));
    } // ~AVLExpiryTree() runs here and must NOT delete heapBatchA or heapBatchC.

    assert(heapBatchA->batchId == 201 && heapBatchA->itemName == "Apples");
    assert(heapBatchB->batchId == 202 && heapBatchB->itemName == "Oranges");
    assert(heapBatchC->batchId == 203 && heapBatchC->itemName == "Pears");

    delete heapBatchA;
    delete heapBatchB;
    delete heapBatchC;
}

void testStressSequentialAndInterleaved() {
    const int BATCH_COUNT = 120;
    FoodBatch batches[BATCH_COUNT];
    AVLExpiryTree tree;

    // Generate 120 batches with scrambled expiry keys and shared expiry groups.
    for (int i = 0; i < BATCH_COUNT; ++i) {
        const int scrambledExpiry = 20260100 + ((i * 37) % 25);
        batches[i] = makeBatch(1000 + i, "Batch", "Mixed", 10 + i, 0,
                               "2026-01-01", scrambledExpiry);
        assert(tree.insertBatch(&batches[i]));
    }
    assert(tree.getSize() == BATCH_COUNT);

    // Verify all 120 are searchable and inorder traversal is strictly ascending.
    for (int i = 0; i < BATCH_COUNT; ++i) {
        assert(tree.searchBatch(batches[i].expiryKey, batches[i].batchId) == &batches[i]);
    }

    FoodBatch* inorder[BATCH_COUNT] = {};
    assert(tree.inorderTraversal(inorder, BATCH_COUNT) == BATCH_COUNT);
    assert(isStrictlyAscending(inorder, BATCH_COUNT));

    // Delete all even-indexed batches.
    for (int i = 0; i < BATCH_COUNT; i += 2) {
        assert(tree.removeBatch(batches[i].expiryKey, batches[i].batchId));
    }
    assert(tree.getSize() == BATCH_COUNT / 2);

    for (int i = 0; i < BATCH_COUNT; ++i) {
        if (i % 2 == 0) {
            assert(tree.searchBatch(batches[i].expiryKey, batches[i].batchId) == nullptr);
        } else {
            assert(tree.searchBatch(batches[i].expiryKey, batches[i].batchId) == &batches[i]);
        }
    }

    FoodBatch* remaining[BATCH_COUNT] = {};
    const int remainingCount = tree.inorderTraversal(remaining, BATCH_COUNT);
    assert(remainingCount == BATCH_COUNT / 2);
    assert(isStrictlyAscending(remaining, remainingCount));
    assert(tree.getEarliestExpiry() == remaining[0]);
}

} // namespace

int main() {
    testEmptyTreeAndBoundaryCases();
    testSingleRotationsLLAndRR();
    testDoubleRotationsLRAndRL();
    testDuplicateExpiryDatesAndCompositeKeys();
    testSearchAndPointerIdentity();
    testDeletionAllCasesAndRebalancing();
    testFefoFlowAndPartialTraversal();
    testMemoryOwnershipAndDestructor();
    testStressSequentialAndInterleaved();

    std::cout << "All AVLExpiryTree tests passed successfully!\n";
    return 0;
}
