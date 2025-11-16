#ifndef SORTS_H
#define SORTS_H

#include <vector>
#include <algorithm>

inline void insertionSort(std::vector<int>& a, size_t l, size_t r) {
    for (size_t i = l + 1; i < r; ++i) {
        int key = a[i];
        size_t j = i;
        while (j > l && a[j - 1] > key) {
            a[j] = a[j - 1];
            --j;
        }
        a[j] = key;
    }
}

inline void mergeRanges(std::vector<int>& a, std::vector<int>& aux, size_t l, size_t m, size_t r) {
    size_t i = l, j = m, k = l;
    while (i < m && j < r) {
        if (a[i] <= a[j]) aux[k++] = a[i++];
        else aux[k++] = a[j++];
    }
    while (i < m) aux[k++] = a[i++];
    while (j < r) aux[k++] = a[j++];
    for (k = l; k < r; ++k) a[k] = aux[k];
}

inline void mergeSort_impl(std::vector<int>& a, std::vector<int>& aux, size_t l, size_t r) {
    if (r - l <= 1) return;
    size_t m = l + (r - l) / 2;
    mergeSort_impl(a, aux, l, m);
    mergeSort_impl(a, aux, m, r);
    mergeRanges(a, aux, l, m, r);
}

inline void mergeSort(std::vector<int>& a) {
    std::vector<int> aux(a.size());
    if (!a.empty()) mergeSort_impl(a, aux, 0, a.size());
}

inline void hybridMergeSort_impl(std::vector<int>& a, std::vector<int>& aux, size_t l, size_t r, size_t threshold) {
    size_t len = r - l;
    if (len <= 1) return;
    if (len <= threshold) {
        insertionSort(a, l, r);
        return;
    }
    size_t m = l + (r - l) / 2;
    hybridMergeSort_impl(a, aux, l, m, threshold);
    hybridMergeSort_impl(a, aux, m, r, threshold);
    mergeRanges(a, aux, l, m, r);
}

inline void hybridMergeSort(std::vector<int>& a, size_t threshold) {
    std::vector<int> aux(a.size());
    if (!a.empty()) hybridMergeSort_impl(a, aux, 0, a.size(), threshold);
}

#endif // SORT_TESTER_H