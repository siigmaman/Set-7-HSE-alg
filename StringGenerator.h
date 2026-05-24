#pragma once
#include <string>
#include <vector>
#include <random>
#include <algorithm>

class StringGenerator {
public:
    static const std::string ALPHABET;

    static std::string randomString(std::mt19937& rng);

    static std::vector<std::string> generateRandomArray(size_t size);

    static std::vector<std::string> generateReversedArray(size_t size);

    static std::vector<std::string> generateAlmostSortedArray(size_t size, size_t swapCount);
};