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
    int n, m, k;
    cin >> n >> m >> k;
    vl a(n), b(m), c(k);
    vl brr;
    for (auto &x : a) {
        cin >> x;
    }
    for (auto &x : b) {
        cin >> x;
    }
    for (auto &x : c) {
        cin >> x;
    }
    int ind = 1;
    rep(i, 1, n - 1) {
        if (a[ind] - a[ind - 1] < a[i] - a[i - 1]) {
            ind = i;
        }
    }
    sort(b.begin(), b.end());
    sort(c.begin(), c.end());
    for (auto &i : b) {
        int l = 0, r = k - 1, mid, v = -1;
        while (l <= r) {
            mid = (l + r) / 2;
            if (i + c[mid] < a[ind - 1]) {
                l = mid + 1;
            }
            else if (i + c[mid] > a[ind]) {
                r = mid - 1;
            }
            else if (i + c[mid] - a[ind - 1] > a[ind] - i - c[mid]) {
                if (v == -1 || max(i + c[v] - a[ind - 1], a[ind] - i - c[v]) >
                        max(i + c[mid] - a[ind - 1], a[ind] - i - c[mid])) {
                    v = mid;
                }
                r = mid - 1;
            }
            else {
                if (v == -1 || max(i + c[v] - a[ind - 1], a[ind] - i - c[v]) >
                        max(i + c[mid] - a[ind - 1], a[ind] - i - c[mid])) {
                    v = mid;
                }
                l = mid + 1;
            }
        }
        if (v != -1) {
            brr.pb(i + c[v]);
        }
    }
    if (!brr.size()) {
        cout << a[ind] - a[ind - 1];
        return;
    }
    ll ans = -INF;
    rep(i, 1, a.size() - 1) {
        if (i != ind) {
            ans = max(ans, a[i] - a[i - 1]);
        }
    }
    ll v = INF;
    for (auto &i : brr) {
        v = min(v, max(a[ind] - i, i - a[ind - 1]));
    }
    cout << max(ans, v);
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
