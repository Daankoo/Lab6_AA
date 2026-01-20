#pragma once

#include <iostream>
#include <vector>
#include <random>
#include <algorithm>
#include <chrono>

using namespace std;

struct SortStats {
    long long comparisons = 0;
    long long copies = 0; 
    long long memory_bytes = 0;
    double time_seconds = 0.0;

    void reset() {
        comparisons = 0;
        copies = 0;
        memory_bytes = 0;
        time_seconds = 0.0;
    }

    void print(const string& name) {
        cout << "--- " << name << " ---\n";
        cout << "Time:        " << time_seconds << " s\n";
        cout << "Comparisons: " << comparisons << "\n";
        cout << "Copies (Ptr):" << copies << "\n";
        cout << "Memory:      " << memory_bytes << " bytes\n";
        cout << "-----------------------\n";
    }
};

struct ListNode {
    int val;
    ListNode* next;
    ListNode(int x) : val(x), next(nullptr) {}
};

inline ListNode* vectorToList(const vector<int>& arr) {
    if (arr.empty()) return nullptr;
    ListNode* head = new ListNode(arr[0]);
    ListNode* current = head;
    for (size_t i = 1; i < arr.size(); i++) {
        current->next = new ListNode(arr[i]);
        current = current->next;
    }
    return head;
}

inline void deleteList(ListNode* head) {
    while (head) {
        ListNode* temp = head;
        head = head->next;
        delete temp;
    }
}

inline bool isListSorted(ListNode* head) {
    while (head && head->next) {
        if (head->val > head->next->val) return false;
        head = head->next;
    }
    return true;
}

inline bool isLess(int a, int b, SortStats& stats) {
    stats.comparisons++;
    return a < b;
}

inline void copyOp(int& dest, int src, SortStats& stats) {
    stats.copies++;
    dest = src;
}

inline vector<int> generateRandomData(int size) {
    vector<int> data(size);
    random_device rd;
    mt19937 g(rd());
    uniform_int_distribution<> distrib(0, size * 5);
    for (int i = 0; i < size; ++i) data[i] = distrib(g);
    return data;
}

inline bool isSorted(const vector<int>& arr) {
    for (size_t i = 1; i < arr.size(); ++i) {
        if (arr[i] < arr[i - 1]) return false;
    }
    return true;
}