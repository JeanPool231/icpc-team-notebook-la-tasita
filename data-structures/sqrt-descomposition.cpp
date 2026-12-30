#include <bits/stdc++.h>
using namespace std;

#define ll long long

struct SqrtDecomp { // Update puntual y Suma en rango
    int n, B;
    vector<ll> a, block;

    SqrtDecomp(const vector<ll>& arr) : n(arr.size()), a(arr) {
        B = max(1, (int)sqrt(n));
        block.assign((n + B - 1) / B, 0);
        for (int i = 0; i < n; i++) {
            block[i / B] += a[i];
        }
    }

    void update(int idx, ll val) {
        block[idx / B] += val - a[idx];
        a[idx] = val;
    }

    ll query(int l, int r) { // [l, r] 0-index
        ll res = 0;
        int bl = l / B, br = r / B;
        if (bl == br) {
            for (int i = l; i <= r; i++) res += a[i];
        } else {
            for (int i = l, end = (bl + 1) * B - 1; i <= end; i++) res += a[i];
            for (int b = bl + 1; b <= br - 1; b++) res += block[b];
            for (int i = br * B; i <= r; i++) res += a[i];
        }
        return res;
    }
};