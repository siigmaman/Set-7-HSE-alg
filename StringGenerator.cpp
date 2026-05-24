#include "StringGenerator.h"
#include <random>
#include <chrono>

const std::string StringGenerator::ALPHABET =
    "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
    "abcdefghijklmnopqrstuvwxyz"
    "0123456789"
    "!@#%:;^&*()-";

std::string StringGenerator::randomString(std::mt19937& rng) {
    std::uniform_int_distribution<int> lenDist(10, 200);
    std::uniform_int_distribution<size_t> charDist(0, ALPHABET.size() - 1);
    int len = lenDist(rng);
    std::string result;
    result.reserve(len);
    for (int i = 0; i < len; ++i) {
        result.push_back(ALPHABET[charDist(rng)]);
    }
    return result;
}

std::vector<std::string> StringGenerator::generateRandomArray(size_t size) {
    static std::mt19937 rng(std::chrono::steady_clock::now().time_since_epoch().count());
    std::vector<std::string> arr(size);
    for (size_t i = 0; i < size; ++i) {
        arr[i] = randomString(rng);
    }
    return arr;
}

std::vector<std::string> StringGenerator::generateReversedArray(size_t size) {
    auto arr = generateRandomArray(size);
    std::sort(arr.begin(), arr.end());
    std::reverse(arr.begin(), arr.end());
    return arr;
}

std::vector<std::string> StringGenerator::generateAlmostSortedArray(size_t size, size_t swapCount) {
    auto arr = generateRandomArray(size);
    std::sort(arr.begin(), arr.end());
    static std::mt19937 rng(std::chrono::steady_clock::now().time_since_epoch().count());
    std::uniform_int_distribution<size_t> dist(0, size - 1);
    for (size_t i = 0; i < swapCount; ++i) {
        size_t a = dist(rng), b = dist(rng);
        std::swap(arr[a], arr[b]);
    }
    return arr;
}