#include <bits/stdc++.h>
using namespace std;

#define ll long long

struct Mo
{ // Consultas offline: Cantidad de elementos distintos en [l, r]
    struct Query
    {
        int l, r, idx;
    };

    int n, B;
    vector<int> a, freq;
    vector<Query> queries;
    ll cur_ans = 0;

    // max_val: valor maximo en arr (si a[i] > 10^6 o negativo, comprimir coordenadas antes)
    Mo(const vector<int> &arr, int max_val) : n(arr.size()), a(arr)
    {
        freq.assign(max_val + 1, 0);
    }

    void add_query(int l, int r)
    { // [l, r] 0-index
        queries.push_back({l, r, (int)queries.size()});
    }

    void add(int idx)
    { // Modificar según el problema
        if (freq[a[idx]] == 0)
            cur_ans++;
        freq[a[idx]]++;
    }

    void remove(int idx)
    { // Modificar según el problema
        freq[a[idx]]--;
        if (freq[a[idx]] == 0)
            cur_ans--;
    }

    vector<ll> solve()
    {
        int q = queries.size();
        B = max(1, (int)(n / sqrt(max(1, q)))); // Bloque óptimo: N / sqrt(Q)

        // Orden por bloque de L y zigzag en R para reducir movimientos de curR
        sort(queries.begin(), queries.end(), [&](const Query &x, const Query &y)
             {
            int bx = x.l / B, by = y.l / B;
            if (bx != by) return bx < by;
            return (bx & 1) ? (x.r > y.r) : (x.r < y.r); });

        vector<ll> ans(q);
        int curL = 0, curR = -1;

        for (const auto &qr : queries)
        {
            // Siempre expandir antes de contraer (evita frecuencias negativas)
            while (curL > qr.l)
                add(--curL);
            while (curR < qr.r)
                add(++curR);
            while (curL < qr.l)
                remove(curL++);
            while (curR > qr.r)
                remove(curR--);

            ans[qr.idx] = cur_ans;
        }
        return ans;
    }
};

/* Uso en main
    Mo mo(a, 1000000);
    for (int i = 0; i < q; i++) {
        int l, r; cin >> l >> r;
        mo.add_query(l - 1, r - 1); // Pasar a 0-index
    }
    vector<ll> res = mo.solve();
    for (ll x : res) cout << x << '\n';
*/