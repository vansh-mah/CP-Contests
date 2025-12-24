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

struct MergeSortTree {
    int n, sz;
    vvvl a;
    MergeSortTree() {}
    MergeSortTree(vl& arr) {
        n = arr.size();
        a.resize(4 * n + 5);
        build(arr, 1, 0, n - 1);
    }
    int lc(int x) { return 2 * x; }
    int rc(int x) { return 2 * x + 1; }
    void build(vl& arr, int x, int l, int r) {
        if (l > r) {
            return;
        }
        int m = (l + r) / 2;
        if (l < r) {
            build(arr, lc(x), l, m);
            build(arr, rc(x), m + 1, r);
        }
        rep(i, l, r) {
            a[x].pb({arr[i], arr[i]});
        }
        sort(a[x].begin(), a[x].end());
        rep(i, 1, r - l) {
            a[x][i][1] += a[x][i - 1][1];
        }
    }
    ll query(int x, int tl, int tr, int l, int r, int v) {
        if (tl > tr || tl > r || tr < l) {
            return 0;
        }
        if (l <= tl && tr <= r) {
            int lo = 0, hi = a[x].size() - 1, mid;
            ll ret = 0;
            while (lo <= hi) {
                mid = (lo + hi) / 2;
                if (a[x][mid][0] <= v) {
                    ret = a[x][mid][1];
                    lo = mid + 1;
                }
                else {
                    hi = mid - 1;
                }
            }
            return ret;
        }
        int mid = (tl + tr) / 2;
        return query(lc(x), tl, mid, l, r, v) +
               query(rc(x), mid + 1, tr, l, r, v);
    }
    ll query(int l, int r, int v) {
        return query(1, 0, n - 1, l - 1, r - 1, v);
    }
};

void solve() {
    int n;
    cin >> n;
    vl a(n);
    for (auto &x : a) {
        cin >> x;
    }
    MergeSortTree mt(a);
    int q;
    cin >> q;
    ll x = 0;
    while (q--) {
        ll l, r, v;
        cin >> l >> r >> v;
        l ^= x;
        r ^= x;
        v ^= x;
        x = mt.query(l, r, v);
        cout << x << "\n";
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
