#include "MergeSorts.h"

static void merge(vector<int>& arr, vector<int>& aux, int lo, int mid, int hi, SortStats& stats) {
    for (int k = lo; k <= hi; k++) {
        copyOp(aux[k], arr[k], stats);
    }

    int i = lo;
    int j = mid + 1;

    for (int k = lo; k <= hi; k++) {
        if (i > mid) {
            copyOp(arr[k], aux[j++], stats);
        }
        else if (j > hi) {
            copyOp(arr[k], aux[i++], stats);
        }
        else if (isLess(aux[j], aux[i], stats)) {
            copyOp(arr[k], aux[j++], stats);
        }
        else {
            copyOp(arr[k], aux[i++], stats);
        }
    }
}

void sortRecursive(vector<int>& arr, vector<int>& aux, int lo, int hi, SortStats& stats) {
    if (hi <= lo) return;

    int mid = lo + (hi - lo) / 2;
    sortRecursive(arr, aux, lo, mid, stats);
    sortRecursive(arr, aux, mid + 1, hi, stats);
    merge(arr, aux, lo, mid, hi, stats);
}

void topDownMergeSort(vector<int>& arr, SortStats& stats) {
    stats.reset();
    auto start = chrono::high_resolution_clock::now();

    int n = arr.size();
    vector<int> aux(n);
    stats.memory_bytes = n * sizeof(int);

    sortRecursive(arr, aux, 0, n - 1, stats);

    auto end = chrono::high_resolution_clock::now();
    chrono::duration<double> diff = end - start;
    stats.time_seconds = diff.count();
}

void bottomUpMergeSort(vector<int>& arr, SortStats& stats) {
    stats.reset();
    auto start = chrono::high_resolution_clock::now();

    int n = arr.size();
    vector<int> aux(n);
    stats.memory_bytes = n * sizeof(int);

    for (int len = 1; len < n; len *= 2) {
        for (int lo = 0; lo < n - len; lo += 2 * len) {
            int mid = lo + len - 1;
            int hi = min(lo + 2 * len - 1, n - 1);
            merge(arr, aux, lo, mid, hi, stats);
        }
    }

    auto end = chrono::high_resolution_clock::now();
    chrono::duration<double> diff = end - start;
    stats.time_seconds = diff.count();
}

static void insertionSort(vector<int>& arr, int lo, int hi, SortStats& stats) {
    for (int i = lo + 1; i <= hi; i++) {
        int j = i;
        while (j > lo && isLess(arr[j], arr[j - 1], stats)) {
            int temp = arr[j];
            copyOp(arr[j], arr[j - 1], stats);
            copyOp(arr[j - 1], temp, stats);
            j--;
        }
    }
}

static void mergeSrcToDst(const vector<int>& src, vector<int>& dst, int lo, int mid, int hi, SortStats& stats) {
    int i = lo;
    int j = mid + 1;

    for (int k = lo; k <= hi; k++) {
        if (i > mid) {
            copyOp(dst[k], src[j++], stats);
        }
        else if (j > hi) {
            copyOp(dst[k], src[i++], stats);
        }
        else if (isLess(src[j], src[i], stats)) {
            copyOp(dst[k], src[j++], stats);
        }
        else {
            copyOp(dst[k], src[i++], stats);
        }
    }
}

void optimizedMergeSort(vector<int>& arr, SortStats& stats) {
    stats.reset();
    auto start = chrono::high_resolution_clock::now();

    int n = arr.size();
    vector<int> aux(n);
    stats.memory_bytes = n * sizeof(int);

    const int CUTOFF = 8;

    for (int lo = 0; lo < n; lo += CUTOFF) {
        int hi = min(lo + CUTOFF - 1, n - 1);
        insertionSort(arr, lo, hi, stats);
    }

    vector<int>* src = &arr;
    vector<int>* dst = &aux;

    for (int len = CUTOFF; len < n; len *= 2) {
        int next_lo = 0;
        for (next_lo = 0; next_lo < n - len; next_lo += 2 * len) {
            int mid = next_lo + len - 1;
            int hi = min(next_lo + 2 * len - 1, n - 1);

            if (isLess((*src)[mid + 1], (*src)[mid], stats) == false) {
                for (int k = next_lo; k <= hi; k++) {
                    copyOp((*dst)[k], (*src)[k], stats);
                }
            }
            else {
                mergeSrcToDst(*src, *dst, next_lo, mid, hi, stats);
            }
        }

        for (int k = next_lo; k < n; k++) {
            copyOp((*dst)[k], (*src)[k], stats);
        }

        swap(src, dst);
    }

    if (src != &arr) {
        for (int i = 0; i < n; i++) {
            copyOp(arr[i], (*src)[i], stats);
        }
    }

    auto end = chrono::high_resolution_clock::now();
    chrono::duration<double> diff = end - start;
    stats.time_seconds = diff.count();
}

static void splitList(ListNode* source, ListNode** frontRef, ListNode** backRef) {
    ListNode* fast;
    ListNode* slow;

    if (source == nullptr || source->next == nullptr) {
        *frontRef = source;
        *backRef = nullptr;
    }
    else {
        slow = source;
        fast = source->next;

        while (fast != nullptr) {
            fast = fast->next;
            if (fast != nullptr) {
                slow = slow->next;
                fast = fast->next;
            }
        }

        *frontRef = source;
        *backRef = slow->next;
        slow->next = nullptr;
    }
}

static ListNode* mergeLists(ListNode* a, ListNode* b, SortStats& stats) {
    ListNode dummy(0);
    ListNode* tail = &dummy;

    while (a != nullptr && b != nullptr) {
        if (isLess(a->val, b->val, stats)) {
            tail->next = a;
            a = a->next;
        }
        else {
            tail->next = b;
            b = b->next;
        }
        stats.copies++;
        tail = tail->next;
    }

    if (a != nullptr) {
        tail->next = a;
    }
    else {
        tail->next = b;
    }

    return dummy.next;
}

static void mergeSortListRec(ListNode** headRef, SortStats& stats) {
    ListNode* head = *headRef;
    ListNode* a;
    ListNode* b;

    if ((head == nullptr) || (head->next == nullptr)) {
        return;
    }

    splitList(head, &a, &b);
    mergeSortListRec(&a, stats);
    mergeSortListRec(&b, stats);
    *headRef = mergeLists(a, b, stats);
}

void linkedListMergeSort(ListNode*& head, SortStats& stats) {
    stats.reset();
    auto start = chrono::high_resolution_clock::now();

    stats.memory_bytes = 0;

    mergeSortListRec(&head, stats);

    auto end = chrono::high_resolution_clock::now();
    chrono::duration<double> diff = end - start;
    stats.time_seconds = diff.count();
}