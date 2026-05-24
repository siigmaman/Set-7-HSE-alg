#include "StringSortTester.h"
#include <algorithm>
#include <random>
#include <chrono>
#include <vector>
#include <string>
#include <cstring>

using namespace std;

static long long* activeCounter = nullptr;

bool compareWithCount(const string& a, const string& b) {
    size_t len = min(a.size(), b.size());
    for (size_t i = 0; i < len; ++i) {
        if (activeCounter) ++(*activeCounter);
        if (a[i] != b[i]) return a[i] < b[i];
    }
    if (activeCounter) ++(*activeCounter);
    return a.size() < b.size();
}

void StringSortTester::stdQuicksort(vector<string>& arr, long long& comparisons) {
    activeCounter = &comparisons;
    sort(arr.begin(), arr.end(), compareWithCount);
    activeCounter = nullptr;
}

void StringSortTester::stdMergesort(vector<string>& arr, long long& comparisons) {
    activeCounter = &comparisons;
    stable_sort(arr.begin(), arr.end(), compareWithCount);
    activeCounter = nullptr;
}

static void ternaryQuickSortCount(vector<string>& arr, int left, int right, int depth, long long& comp) {
    if (left >= right) return;
    auto getChar = [depth](const string& s) -> char {
        return depth < (int)s.size() ? s[depth] : 0;
    };
    int mid = left + (right - left) / 2;
    char ca = getChar(arr[left]), cb = getChar(arr[mid]), cc = getChar(arr[right]);
    char pivot;
    if ((ca <= cb && cb <= cc) || (cc <= cb && cb <= ca)) pivot = cb;
    else if ((cb <= ca && ca <= cc) || (cc <= ca && ca <= cb)) pivot = ca;
    else pivot = cc;
    int lt = left, gt = right;
    int i = left;
    while (i <= gt) {
        char cur = getChar(arr[i]);
        ++comp;
        if (cur < pivot) {
            swap(arr[lt++], arr[i++]);
        } else if (cur > pivot) {
            ++comp;
            swap(arr[i], arr[gt--]);
        } else {
            ++i;
        }
    }
    ternaryQuickSortCount(arr, left, lt - 1, depth, comp);
    if (pivot != 0) ternaryQuickSortCount(arr, lt, gt, depth + 1, comp);
    ternaryQuickSortCount(arr, gt + 1, right, depth, comp);
}

void StringSortTester::stringTernaryQuickSort(vector<string>& arr, long long& comparisons) {
    ternaryQuickSortCount(arr, 0, (int)arr.size() - 1, 0, comparisons);
}

static void mergeWithCount(vector<string>& arr, int l, int m, int r, vector<string>& buffer, long long& comp) {
    int i = l, j = m + 1, k = l;
    while (i <= m && j <= r) {
        const string& a = arr[i];
        const string& b = arr[j];
        size_t len = min(a.size(), b.size());
        bool less = false;
        for (size_t t = 0; t < len; ++t) {
            ++comp;
            if (a[t] != b[t]) {
                less = a[t] < b[t];
                break;
            }
        }
        if (less) {
            buffer[k++] = arr[i++];
        } else {
            if (a.size() == b.size() && len == a.size()) {
                ++comp;
                less = false;
            } else if (a.size() < b.size()) {
                less = true;
            } else {
                less = false;
            }
            if (less) buffer[k++] = arr[i++];
            else buffer[k++] = arr[j++];
        }
    }
    while (i <= m) buffer[k++] = arr[i++];
    while (j <= r) buffer[k++] = arr[j++];
    for (int t = l; t <= r; ++t) arr[t] = buffer[t];
}

static void mergeSortCount(vector<string>& arr, int l, int r, vector<string>& buffer, long long& comp) {
    if (l >= r) return;
    int m = (l + r) / 2;
    mergeSortCount(arr, l, m, buffer, comp);
    mergeSortCount(arr, m + 1, r, buffer, comp);
    mergeWithCount(arr, l, m, r, buffer, comp);
}

void StringSortTester::stringMergeSortLCP(vector<string>& arr, long long& comparisons) {
    vector<string> buffer(arr.size());
    mergeSortCount(arr, 0, (int)arr.size() - 1, buffer, comparisons);
}

static int charIndexCount(char c) {
    const string ALPH = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789!@#%:;^&*()-";
    size_t pos = ALPH.find(c);
    return pos != string::npos ? (int)pos : -1;
}

static void msdRadixNoSwitch(vector<string>& arr, int left, int right, int depth, long long& comp) {
    if (left >= right) return;
    const int R = 74;
    vector<int> count(R + 2, 0);
    for (int i = left; i <= right; ++i) {
        int idx = (depth < (int)arr[i].size()) ? charIndexCount(arr[i][depth]) + 1 : 0;
        count[idx + 1]++;
        ++comp;
    }
    for (int i = 1; i <= R + 1; ++i) count[i] += count[i - 1];
    vector<string> aux(right - left + 1);
    for (int i = left; i <= right; ++i) {
        int idx = (depth < (int)arr[i].size()) ? charIndexCount(arr[i][depth]) + 1 : 0;
        aux[count[idx]++] = arr[i];
    }
    for (int i = left; i <= right; ++i) arr[i] = aux[i - left];
    int start = left;
    for (int c = 1; c <= R; ++c) {
        int end = left + count[c] - 1;
        if (start <= end) msdRadixNoSwitch(arr, start, end, depth + 1, comp);
        start = left + count[c];
    }
}

void StringSortTester::msdRadixSortNoSwitch(vector<string>& arr, long long& comparisons) {
    msdRadixNoSwitch(arr, 0, (int)arr.size() - 1, 0, comparisons);
}

static void ternaryQuickCount(vector<string>& arr, int left, int right, int depth, long long& comp); // forward

static void msdRadixWithSwitch(vector<string>& arr, int left, int right, int depth, long long& comp) {
    if (left >= right) return;
    if (right - left + 1 < 74) {
        ternaryQuickCount(arr, left, right, depth, comp);
        return;
    }
    const int R = 74;
    vector<int> count(R + 2, 0);
    for (int i = left; i <= right; ++i) {
        int idx = (depth < (int)arr[i].size()) ? charIndexCount(arr[i][depth]) + 1 : 0;
        count[idx + 1]++;
        ++comp;
    }
    for (int i = 1; i <= R + 1; ++i) count[i] += count[i - 1];
    vector<string> aux(right - left + 1);
    for (int i = left; i <= right; ++i) {
        int idx = (depth < (int)arr[i].size()) ? charIndexCount(arr[i][depth]) + 1 : 0;
        aux[count[idx]++] = arr[i];
    }
    for (int i = left; i <= right; ++i) arr[i] = aux[i - left];
    int start = left;
    for (int c = 1; c <= R; ++c) {
        int end = left + count[c] - 1;
        if (start <= end) msdRadixWithSwitch(arr, start, end, depth + 1, comp);
        start = left + count[c];
    }
}

static void ternaryQuickCount(vector<string>& arr, int left, int right, int depth, long long& comp) {
    if (left >= right) return;
    auto getChar = [depth](const string& s) -> char {
        return depth < (int)s.size() ? s[depth] : 0;
    };
    int mid = left + (right - left) / 2;
    char ca = getChar(arr[left]), cb = getChar(arr[mid]), cc = getChar(arr[right]);
    char pivot;
    if ((ca <= cb && cb <= cc) || (cc <= cb && cb <= ca)) pivot = cb;
    else if ((cb <= ca && ca <= cc) || (cc <= ca && ca <= cb)) pivot = ca;
    else pivot = cc;
    int lt = left, gt = right;
    int i = left;
    while (i <= gt) {
        char cur = getChar(arr[i]);
        ++comp;
        if (cur < pivot) swap(arr[lt++], arr[i++]);
        else if (cur > pivot) swap(arr[i], arr[gt--]);
        else ++i;
    }
    ternaryQuickCount(arr, left, lt - 1, depth, comp);
    if (pivot != 0) ternaryQuickCount(arr, lt, gt, depth + 1, comp);
    ternaryQuickCount(arr, gt + 1, right, depth, comp);
}

void StringSortTester::msdRadixSortWithSwitch(vector<string>& arr, long long& comparisons) {
    msdRadixWithSwitch(arr, 0, (int)arr.size() - 1, 0, comparisons);
}

StringSortTester::Result StringSortTester::measure(const SortFunction& sortFunc, vector<string> data, int repeats) {
    double totalTime = 0.0;
    long long totalComparisons = 0;
    for (int i = 0; i < repeats; ++i) {
        vector<string> copy = data;
        long long comp = 0;
        auto start = chrono::high_resolution_clock::now();
        sortFunc(copy, comp);
        auto end = chrono::high_resolution_clock::now();
        totalTime += chrono::duration<double, milli>(end - start).count();
        totalComparisons += comp;
    }
    return {totalTime / repeats, totalComparisons / repeats};
}