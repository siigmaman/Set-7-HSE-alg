#include <iostream>
#include <vector>
#include <string>

using namespace std;

const int R = 256;

int charAt(const string& s, int d) {
    if (d >= (int)s.size()) return -1;
    return (unsigned char)s[d];
}

void msd(vector<string>& a, int l, int r, int d) {
    if (l >= r) return;

    vector<int> count(R + 2, 0);

    for (int i = l; i <= r; ++i) {
        count[charAt(a[i], d) + 2]++;
    }

    for (int i = 0; i < R + 1; ++i) {
        count[i + 1] += count[i];
    }

    vector<int> start = count;

    vector<string> aux(r - l + 1);

    for (int i = l; i <= r; ++i) {
        int c = charAt(a[i], d);
        aux[count[c + 1]++] = a[i];
    }

    for (int i = l; i <= r; ++i) {
        a[i] = aux[i - l];
    }

    for (int i = 0; i < R; ++i) {
        int nl = l + start[i];
        int nr = l + start[i + 1] - 1;

        if (nl < nr) {
            msd(a, nl, nr, d + 1);
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    cin.ignore();

    vector<string> a(n);

    for (int i = 0; i < n; ++i) {
        getline(cin, a[i]);
    }

    if (n > 0) {
        msd(a, 0, n - 1, 0);
    }

    for (const string& s : a) {
        cout << s << '\n';
    }

    return 0;
}