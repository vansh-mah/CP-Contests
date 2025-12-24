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

void solve() {
    int n;
    cin >> n;
    vi a(n), h(n);
    for (auto &x : h) {
        cin >> x;
    }
    for (auto &x : a) {
        cin >> x;
    }
    vl st(4 * n + 5, 0);
    function<void(int, int, int, int, ll v)> upd = [&](int x, int tl, int tr, int t, ll v) {
        if (tl > tr || tl > t || tr < t) {
            return;
        }
        if (tl == tr && tl == t) {
            st[x] = max(st[x], v);
        }
        else {
            int m = (tl + tr) / 2;
            upd(2 * x, tl, m, t, v);
            upd(2 * x + 1, m + 1, tr, t, v);
            st[x] = max(st[2 * x], st[2 * x + 1]);
        }
    };
    function<ll(int, int, int, int, int)> query = [&](int x, int l, int r, int tl, int tr) -> ll {
        if (tl > tr || tl > r || tr < l) {
            return -1;
        }
        if (l <= tl && tr <= r) {
            return st[x];
        }
        else {
            int m = (tl + tr) / 2;
            return max(query(2 * x, l, r, tl, m), query(2 * x + 1, l, r, m + 1, tr));
        }
    };
    rep(i, 0, n - 1) {
        upd(1, 0, n, h[i], a[i] + query(1, 0, h[i] - 1, 0, n));
    }
    cout << query(1, 0, n, 0, n);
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
