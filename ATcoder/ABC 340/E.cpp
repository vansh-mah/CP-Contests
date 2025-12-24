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
int gcd(int _x, int _y) { return _y == 0 ? _x : gcd(_y, _x % _y);}
int lcm(int _x, int _y) { return min(1ll * _x * _y / gcd(_x, _y), (ll)INT_MAX); }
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
        st.assign(8 * n, 0);
        lazy.assign(8 * n, 0);
    }
    SegTree(vi a) {
        n = a.size();
        st.assign(8 * n, 0);
        lazy.assign(8 * n, 0);
        rep(i, 0, n - 1) {
            update(i, i, a[i]);
        }
    }
    int lc(int x) { return 2 * x; }
    int rc(int x) { return 2 * x + 1; }
    void pushdown(int x) {
        st[lc(x)] += lazy[x];
        lazy[lc(x)] += lazy[x];
        st[rc(x)] += lazy[x];
        lazy[rc(x)] += lazy[x];
        lazy[x] = 0;
    }
    void pushup(int x) { st[x] = st[lc(x)] + st[rc(x)]; }
    void update(int x, int tl, int tr, int l, int r, ll v) {
        if (tl > tr || tl > r || tr < l) {
            return;
        }
        if (lazy[x] && tl != tr) {
            pushdown(x);
        }
        if (tl >= l && tr <= r) {
            st[x] += v;
            if (tl != tr) {
                lazy[x] += v;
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
            return 0;
        }
        if (lazy[x] && tl != tr) {
            pushdown(x);
        }
        if (tl >= l && tr <= r) {
            return st[x];
        }
        int m = (tl + tr) / 2;
        return query(lc(x), tl, m, l, r) + query(rc(x), m + 1, tr, l, r);
    }
    void update(int l, int r, ll v) { update(1, 0, n - 1, l, r, v); }
    ll query(int l, int r) { return query(1, 0, n - 1, l, r); }
};


void solve() {
    int n, m;
    cin >> n >> m;
    SegTree st(n);
    rep(i, 0, n - 1) {
        int x;
        cin >> x;
        st.update(i, i, x);
    }
    rep(i, 1, m) {
        int x;
        cin >> x;
        ll v = st.query(x, x), r = v / n, c = v % n;
        st.update(x, x, -v);
        if (r) {
            st.update(0, n - 1, r);
        }
        if (c && c <= n - 1 - x) {
            st.update(x + 1, x + c, 1);
        }
        else if (c) {
            st.update(x + 1, n - 1, 1);
            st.update(0, c - (n - 1 - x) - 1, 1);
        }
    }
    rep(i, 0, n - 1) {
        cout << st.query(i, i) << " ";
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
