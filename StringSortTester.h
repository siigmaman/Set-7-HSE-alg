#pragma once
#include <vector>
#include <string>
#include <functional>
#include <chrono>

class StringSortTester {
public:
    using SortFunction = std::function<void(std::vector<std::string>&, long long&)>;

    static void stdQuicksort(std::vector<std::string>& arr, long long& comparisons);
    static void stdMergesort(std::vector<std::string>& arr, long long& comparisons);

    static void stringTernaryQuickSort(std::vector<std::string>& arr, long long& comparisons);
    static void stringMergeSortLCP(std::vector<std::string>& arr, long long& comparisons);
    static void msdRadixSortNoSwitch(std::vector<std::string>& arr, long long& comparisons);
    static void msdRadixSortWithSwitch(std::vector<std::string>& arr, long long& comparisons);

    struct Result {
        double avgTimeMs;
        long long avgComparisons;
    };
    static Result measure(const SortFunction& sortFunc, std::vector<std::string> data, int repeats = 5);
};