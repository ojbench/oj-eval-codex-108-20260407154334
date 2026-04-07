#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    if (!(cin >> n >> m)) return 0;

    struct Item { int p, w; long long v; };
    vector<Item> items(n);
    for (int i = 0; i < n; ++i) {
        int p, w; long long v;
        cin >> p >> w >> v;
        items[i] = {p, w, v};
    }

    vector<long long> dp(m + 1, 0LL);

    for (const auto &it : items) {
        int p = it.p;
        int w = it.w;
        long long v = it.v;
        if (w <= 0 || p <= 0) continue;

        // Binary splitting for bounded knapsack
        int k = 1;
        int remaining = p;
        while (remaining > 0) {
            int cnt = min(k, remaining);
            int tw = w * cnt;
            long long tv = v * cnt;
            for (int j = m; j >= tw; --j) {
                long long cand = dp[j - tw] + tv;
                if (cand > dp[j]) dp[j] = cand;
            }
            remaining -= cnt;
            if (k <= (INT_MAX >> 1)) k <<= 1;
            else k = remaining;
        }
    }

    cout << *max_element(dp.begin(), dp.end()) << '\n';
    return 0;
}
