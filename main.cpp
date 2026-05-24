#include "StringGenerator.h"
#include "StringSortTester.h"
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <map>

using namespace std;

int main() {
    vector<int> sizes;
    for (int s = 100; s <= 3000; s += 100) sizes.push_back(s);
    vector<string> types = {"random", "reversed", "almost"};
    map<string, function<vector<string>(size_t)>> generators;
    generators["random"] = StringGenerator::generateRandomArray;
    generators["reversed"] = StringGenerator::generateReversedArray;
    generators["almost"] = [](size_t n) { return StringGenerator::generateAlmostSortedArray(n, n / 20); };

    vector<pair<string, StringSortTester::SortFunction>> algorithms = {
        {"std_quicksort", StringSortTester::stdQuicksort},
        {"std_mergesort", StringSortTester::stdMergesort},
        {"ternary_quicksort", StringSortTester::stringTernaryQuickSort},
        {"merge_lcp", StringSortTester::stringMergeSortLCP},
        {"msd_radix_noswitch", StringSortTester::msdRadixSortNoSwitch},
        {"msd_radix_switch", StringSortTester::msdRadixSortWithSwitch}
    };

    for (const string& type : types) {
        ofstream file("results_" + type + ".csv");
        file << "size,algorithm,time_ms,comparisons\n";
        for (int size : sizes) {
            cout << "Generating " << type << " size " << size << endl;
            auto data = generators[type](size);
            for (auto& [name, func] : algorithms) {
                cout << "  Running " << name << "...";
                auto res = StringSortTester::measure(func, data, 5);
                file << size << "," << name << "," << res.avgTimeMs << "," << res.avgComparisons << "\n";
                cout << " done. Time: " << res.avgTimeMs << " ms, comps: " << res.avgComparisons << endl;
            }
        }
        file.close();
    }
    cout << "All measurements completed. CSV files generated." << endl;
    return 0;
}