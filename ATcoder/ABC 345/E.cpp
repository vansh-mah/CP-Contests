#include <bits/stdc++.h>

#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace __gnu_pbds;
#define ordered_set tree<int, null_type,less<int>, rb_tree_tag,tree_order_statistics_node_update>

using namespace std;
#define ll long long
#define ull unsigned long long
#define INF 1e18
#define pb push_back
#define pr pop_back
#define rep(a, b, c) for (int(a) = (b); (a) <= (c); ++(a))
#define irep(a, b, c) for (int(a) = (b); (a) >= (c); --(a))
#define pi pair<int, int>
#define pl pair<ll, ll>
#define vi vector<int>
#define vb vector<bool>
#define vl vector<ll>
#define vpi vector<pair<int, int>>
#define vpl vector<pair<ll, ll>>
#define vvi vector<vector<int>>
#define vvl vector<vector<ll>>
#define vvvi vector<vector<vector<int>>>
#define vvvl vector<vector<vector<ll>>>
ll M = 1e9 + 7;

//---------------------------------------------//
ll gcd(ll _x, ll _y) { return _y == 0 ? _x : gcd(_y, _x % _y);}
ll lcm(ll _x, ll _y) { return _x * _y / gcd(_x, _y); }
ll exppow(ll _x, ll _y, ll _M = M) {
    _x %= _M;
    ll _r = 1;
    while (_y > 0) {
        if (_y % 2) {
            _r = (_r * _x) % _M;
        }
        _x = (_x * _x) % _M;
        _y /= 2;
    }
    return _r;
}
ll fracmod(ll _x, ll _y, ll _M = M) {
    ll _z = gcd(_x, _y);
    _x = _x / _z;
    _y = _y / _z;
    return (_x * exppow(_y, _M - 2, _M)) % _M;
}

//---------------------------------------------//

struct SegTree {
    int n;
    vl st, lazy;
    SegTree() {}
    SegTree(int N) {
        n = N;
        st.assign(4 * n + 5, -INF);
        lazy.assign(4 * n + 5, 0);
    }
    int lc(int x) { return 2 * x; }
    int rc(int x) { return 2 * x + 1; }
    void pushup(int x) { st[x] = max(st[lc(x)], st[rc(x)]); }
    void pushdown(int x) {
        st[lc(x)] = lazy[x];
        lazy[lc(x)] = lazy[x];
        st[rc(x)] = lazy[x];
        lazy[rc(x)] = lazy[x];
        lazy[x] = 0;
    }
    void update(int x, int tl, int tr, int l, int r, ll v) {
        if (tl > tr || tl > r || tr < l) {
            return;
        }
        if (lazy[x] && tl < tr) {
            pushdown(x);
        }
        if (l <= tl && tr <= r) {
            st[x] = v;
            if (tl < tr) {
                lazy[x] = v;
                pushdown(x);
            }
        }
        else {
            int m = (tl + tr) / 2;
            update(lc(x), tl, m, l, r, v);
            update(rc(x), m + 1, tr, l, r, v);
            pushup(x);
        }
    }
    ll query(int x, int tl, int tr, int l, int r) {
        if (tl > tr || tl > r || tr < l) {
            return -INF;
        }
        if (lazy[x] && tl < tr) {
            pushdown(x);
        }
        if (l <= tl && tr <= r) {
            return st[x];
        }
        int m = (tl + tr) / 2;
        return max(query(lc(x), tl, m, l, r), query(rc(x), m + 1, tr, l, r));
    }
    void update(int l, int r, ll v) {
        if (l > r) {
            return;
        }
        update(1, 0, n - 1, l, r, v);
    }
    ll query(int l, int r) {
        if (l > r) {
            return -INF;
        }
        return query(1, 0, n - 1, l, r);
    }
};


void solve() {
    int n, k;
    cin >> n >> k;
    vi a(n), v(n);
    rep(i, 0, n - 1) {
        cin >> a[i] >> v[i];
    }
    vector<SegTree> dp(k + 1);
    rep(i, 0, k) {
        dp[i] = SegTree(n + 1);
    }
    dp[0].update(0, 0, 0);
    rep(i, 0, n - 1) {
        vl val(k + 1, -INF);
        irep(j, k, 0) {
            val[j] = v[i] + max(dp[j].query(0, a[i] - 1), dp[j].query(a[i] + 1, n));
        }
        dp[k].update(0, n, -INF);
        irep(j, k, 0) {
            if (j) {
                swap(dp[j - 1], dp[j]);
            }
            if (dp[j].query(a[i], a[i]) < val[j]) {
                dp[j].update(a[i], a[i], val[j]);
            }
        }
        // cout << i + 1 << ":\n";
        // rep(j, 0, n) {
        //     rep(l, 0, k) {
        //         cout << j << " " << l << ": " << dp[l].query(j, j) << "\n";
        //     }
        // }
    }
    cout << max(-1ll, dp[k].query(0, n));
}

int main() {
    cin.sync_with_stdio(false);
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

#ifndef ONLINE_JUDGE
    freopen("input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);
#endif

    int tt = 1;
    // cin >> tt;
    for (int TT = 1; TT <= tt; TT++) {
        solve();
        cout << "\n";
    }
}
