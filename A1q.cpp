#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

void ternaryQuickSort(vector<string>& arr, int left, int right, int depth) {
    if (left >= right) return;
    int mid = left + (right - left) / 2;
    string& a = arr[left];
    string& b = arr[mid];
    string& c = arr[right];
    char pivot;
    auto getChar = [depth](const string& s) -> char {
        return depth < (int)s.size() ? s[depth] : 0;
    };
    char ca = getChar(a), cb = getChar(b), cc = getChar(c);
    if ((ca <= cb && cb <= cc) || (cc <= cb && cb <= ca)) pivot = cb;
    else if ((cb <= ca && ca <= cc) || (cc <= ca && ca <= cb)) pivot = ca;
    else pivot = cc;
    int lt = left, gt = right;
    int i = left;
    while (i <= gt) {
        char cur = getChar(arr[i]);
        if (cur < pivot) {
            swap(arr[lt], arr[i]);
            ++lt; ++i;
        } else if (cur > pivot) {
            swap(arr[i], arr[gt]);
            --gt;
        } else {
            ++i;
        }
    }
    ternaryQuickSort(arr, left, lt - 1, depth);
    if (pivot != 0) {
        ternaryQuickSort(arr, lt, gt, depth + 1);
    }
    ternaryQuickSort(arr, gt + 1, right, depth);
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
    ternaryQuickSort(arr, 0, n - 1, 0);
    for (const auto& s : arr) cout << s << '\n';
    return 0;
}