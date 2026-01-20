#pragma once
#include "SortContext.h"

void topDownMergeSort(vector<int>& arr, SortStats& stats);
void bottomUpMergeSort(vector<int>& arr, SortStats& stats);
void optimizedMergeSort(vector<int>& arr, SortStats& stats);
void linkedListMergeSort(ListNode*& head, SortStats& stats);
