#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

int lcp(const string& a, const string& b) {
    int i = 0;
    while (i < (int)a.size() && i < (int)b.size() && a[i] == b[i]) ++i;
    return i;
}

bool lessWithLCP(const string& a, const string& b, int d, int& common) {
    int len = min(a.size(), b.size());
    for (int i = d; i < len; ++i) {
        if (a[i] != b[i]) {
            common = i;
            return a[i] < b[i];
        }
    }
    common = len;
    return a.size() < b.size();
}

void merge(vector<string>& arr, int l, int m, int r, vector<string>& buffer) {
    int i = l, j = m + 1, k = l;
    while (i <= m && j <= r) {
        int common = 0;
        if (lessWithLCP(arr[i], arr[j], 0, common))
            buffer[k++] = arr[i++];
        else
            buffer[k++] = arr[j++];
    }
    while (i <= m) buffer[k++] = arr[i++];
    while (j <= r) buffer[k++] = arr[j++];
    for (int t = l; t <= r; ++t) arr[t] = buffer[t];
}

void mergeSort(vector<string>& arr, int l, int r, vector<string>& buffer) {
    if (l >= r) return;
    int m = (l + r) / 2;
    mergeSort(arr, l, m, buffer);
    mergeSort(arr, m + 1, r, buffer);
    merge(arr, l, m, r, buffer);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    cin.ignore();
    vector<string> arr(n);
    for (int i = 0; i < n; ++i) {
        getline(cin, arr[i]);
    }
    vector<string> buffer(n);
    mergeSort(arr, 0, n - 1, buffer);
    for (const auto& s : arr) {
        cout << s << '\n';
    }
    return 0;
}