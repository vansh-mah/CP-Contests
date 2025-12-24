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
ll M = 998244353;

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
    vector<multiset<int>> st;
    SegTree() {}
    SegTree(vi a) {
        n = a.size();
        st.resize(8 * n);
        rep(i, 0, n - 1) {
            update(i, i, a[i], 1);
        }
    }
    int lc(int x) { return 2 * x; }
    int rc(int x) { return 2 * x + 1; }
    void update(int x, int tl, int tr, int l, int r, int v, bool t) {
        if (tl > tr || tl > r || tr < l) {
            return;
        }
        if (l <= tl && tr <= r) {
            if (t) {
                st[x].insert(v);
            }
            else {
                st[x].erase(st[x].find(v));
            }
        }
        else {
            int m = (tl + tr) / 2;
            update(lc(x), tl, m, l, r, v, t);
            update(rc(x), m + 1, tr, l, r, v, t);
        }
    }
    int query(int x, int tl, int tr, int v) {
        int ret = -1;
        if (tl > tr || tl > v || tr < v) {
            return ret;
        }
        if (tl <= v && v <= tr && st[x].size()) {
            ret = max(ret, *st[x].rbegin());
        }
        if (tl < tr) {
            int m = (tl + tr) / 2;
            ret = max(ret, query(lc(x), tl, m, v));
            ret = max(ret, query(rc(x), m + 1, tr, v));
        }
        return ret;
    }
    void update(int l, int r, int v, bool t) { update(1, 0, n - 1, l, r, v, t); }
    int query(int v) { return query(1, 0, n - 1, v); }
};


void solve() {
    int n;
    cin >> n;
    vi a(n);
    for (auto &x : a) {
        cin >> x;
    }
    SegTree st(a);
    int q;
    cin >> q;
    vvi query(q);
    rep(i, 0, q - 1) {
        int t;
        cin >> t;
        if (t == 1) {
            int l, r, x;
            cin >> l >> r >> x;
            l--, r--;
            st.update(l, r, x, 1);
            query[i] = {l, r, x};
        }
        else if (t == 2) {
            int v;
            cin >> v;
            st.update(query[v - 1][0], query[v - 1][1], query[v - 1][2], 0);
        }
        else {
            int v;
            cin >> v;
            cout << st.query(v - 1) << "\n";
        }
    }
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
