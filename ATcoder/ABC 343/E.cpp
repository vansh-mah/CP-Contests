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
    vector<map<int, int>> st;
    SegTree() {}
    SegTree(vi a) {
        n = a.size();
        st.resize(8 * n);
        rep(i, 0, n - 1) {
            update(i, a[i]);
        }
    }
    int lc(int x) { return 2 * x; }
    int rc(int x) { return 2 * x + 1; }
    void pushup(int x) {
        st[x].clear();
        for (auto &itr : st[lc(x)]) {
            st[x][itr.first] += itr.second;
        }
        for (auto &itr : st[rc(x)]) {
            st[x][itr.first] += itr.second;
        }
    }
    void update(int x, int tl, int tr, int l, int v) {
        if (tl > tr || tl > l || tr < l) {
            return;
        }
        if (tl == tr && tl == l) {
            st[x].clear();
            st[x][v] = 1;
        }
        else {
            int m = (tl + tr) / 2;
            update(lc(x), tl, m, l, v);
            update(rc(x), m + 1, tr, l, v);
            pushup(x);
            while (st[x].size() > 2) {
                st[x].erase(st[x].begin()->first);
            }
        }
    }
    void query(int x, int tl, int tr, int l, int r, map<int, int>& ret) {
        if (tl > tr || tl > r || tr < l) {
            return;
        }
        if (l <= tl && tr <= r) {
            if (st[x].size()) {
                auto itr = st[x].end();
                itr--;
                ret[itr->first] += itr->second;
                if (itr != st[x].begin()) {
                    itr--;
                    ret[itr->first] += itr->second;
                }
            }
            while (ret.size() > 2) {
                ret.erase(ret.begin()->first);
            }
            return;
        }
        int m = (tl + tr) / 2;
        query(lc(x), tl, m, l, r, ret);
        query(rc(x), m + 1, tr, l, r, ret);
        return;
    }
    void update(int l, int v) { update(1, 0, n - 1, l, v); }
    void query(int l, int r, map<int, int>& ret) {
        return query(1, 0, n - 1, l, r, ret);
    }
};


void solve() {
    int n, q;
    cin >> n >> q;
    vi a(n);
    for (auto &x : a) {
        cin >> x;
    }
    SegTree st(a);
    while (q--) {
        int t, x, y;
        cin >> t >> x >> y;
        if (t == 1) {
            st.update(x - 1, y);
        }
        else {
            map<int, int> arr;
            st.query(x - 1, y - 1, arr);
            if (arr.size() <= 1) {
                cout << 0 << "\n";
            }
            else {
                cout << arr.begin()->second << "\n";
            }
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
