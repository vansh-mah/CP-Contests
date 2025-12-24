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

struct SegTreeMax {
    int n;
    vi st, ind;
    SegTreeMax() {}
    SegTreeMax(vi a) {
        n = a.size();
        st.resize(8 * n);
        ind.resize(8 * n);
        rep(i, 0, n - 1) {
            update(i, i, a[i]);
        }
    }
    int lc(int x) { return 2 * x; }
    int rc(int x) { return 2 * x + 1; }
    void pushup(int x) {
        if (st[lc(x)] > st[rc(x)]) {
            st[x] = st[lc(x)];
            ind[x] = ind[lc(x)];
        }
        else {
            st[x] = st[rc(x)];
            ind[x] = ind[rc(x)];
        }
    }
    void update(int x, int tl, int tr, int l, int r, int v) {
        if (tl > tr || tl > r || tr < l) {
            return;
        }
        if (tl >= l && tr <= r) {
            st[x] = v;
            ind[x] = l;
        }
        else {
            int m = (tl + tr) / 2;
            update(lc(x), tl, m, l, r, v);
            update(rc(x), m + 1, tr, l, r, v);
            pushup(x);
        }
    }
    pi query(int x, int tl, int tr, int l, int r) {
        if (tl > tr || tl > r || tr < l) {
            return { -1e9, -1};
        }
        if (tl >= l && tr <= r) {
            return {st[x], ind[x]};
        }
        int m = (tl + tr) / 2;
        pi left = query(lc(x), tl, m, l, r), right = query(rc(x), m + 1, tr, l, r);
        if (left.first > right.first) {
            return left;
        }
        return right;
    }
    void update(int l, int r, int v) { update(1, 0, n - 1, l, r, v); }
    pi query(int l, int r) { return query(1, 0, n - 1, l, r); }
};

struct SegTreeMin {
    int n;
    vi st, ind;
    SegTreeMin() {}
    SegTreeMin(vi a) {
        n = a.size();
        st.resize(8 * n);
        ind.resize(8 * n);
        rep(i, 0, n - 1) {
            update(i, i, a[i]);
        }
    }
    int lc(int x) { return 2 * x; }
    int rc(int x) { return 2 * x + 1; }
    void pushup(int x) {
        if (st[lc(x)] < st[rc(x)]) {
            st[x] = st[lc(x)];
            ind[x] = ind[lc(x)];
        }
        else {
            st[x] = st[rc(x)];
            ind[x] = ind[rc(x)];
        }
    }
    void update(int x, int tl, int tr, int l, int r, int v) {
        if (tl > tr || tl > r || tr < l) {
            return;
        }
        if (tl >= l && tr <= r) {
            st[x] = v;
            ind[x] = l;
        }
        else {
            int m = (tl + tr) / 2;
            update(lc(x), tl, m, l, r, v);
            update(rc(x), m + 1, tr, l, r, v);
            pushup(x);
        }
    }
    pi query(int x, int tl, int tr, int l, int r) {
        if (tl > tr || tl > r || tr < l) {
            return {1e9, -1};
        }
        if (tl >= l && tr <= r) {
            return {st[x], ind[x]};
        }
        int m = (tl + tr) / 2;
        pi left = query(lc(x), tl, m, l, r), right = query(rc(x), m + 1, tr, l, r);
        if (left.first < right.first) {
            return left;
        }
        return right;
    }
    void update(int l, int r, int v) { update(1, 0, n - 1, l, r, v); }
    pi query(int l, int r) { return query(1, 0, n - 1, l, r); }
};

void solve() {
    int n;
    cin >> n;
    vi a(n, 0);
    for (auto &x : a) {
        cin >> x;
    }
    SegTreeMax stmax(a);
    SegTreeMin stmin(a);
    int q;
    cin >> q;
    while (q--) {
        int l, r;
        cin >> l >> r;
        pi x = stmax.query(l - 1, r - 1), y = stmin.query(l - 1, r - 1);
        if (x.second == y.second) {
            cout << -1 << " " << -1 << "\n";
        }
        else {
            cout << x.second + 1 << " " << y.second + 1 << "\n";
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
    cin >> tt;
    for (int TT = 1; TT <= tt; TT++) {
        solve();
        cout << "\n";
    }
}
