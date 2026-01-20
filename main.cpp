#include <iostream>
#include "SortContext.h"
#include "MergeSorts.h"

int main() {
    int N = 50000;
    cout << "Generating " << N << " random elements...\n";

    vector<int> originalData = generateRandomData(N);
    SortStats stats;

    {
        vector<int> d = originalData;
        topDownMergeSort(d, stats);
        stats.print("Array: Top-Down");
    }

    {
        vector<int> d = originalData;
        bottomUpMergeSort(d, stats);
        stats.print("Array: Bottom-Up");
    }

    {
        vector<int> d = originalData;
        optimizedMergeSort(d, stats);
        stats.print("Array: Optimized");
    }

    {
        ListNode* head = vectorToList(originalData);

        cout << "\n--- TEST 4: Linked List Merge Sort ---\n";
        linkedListMergeSort(head, stats);
        stats.print("Linked List Sort");

        if (!isListSorted(head)) cout << "ERROR: List not sorted!\n";

        deleteList(head);
    }

    return 0;
}