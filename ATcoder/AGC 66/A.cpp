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

void solve() {
    int n, d;
    cin >> n >> d;
    vvi a(n, vi(n));
    for (auto &i : a) {
        for (auto &j : i) {
            cin >> j;
        }
    }
    vvi odd = a, eve = a;
    int oss = 0, ess = 0;
    rep(i, 0, n - 1) {
        rep(j, 0, n - 1) {
            vi b, arr = {a[i][j]};
            if (i) {
                b.pb(a[i - 1][j]);
            }
            if (i < n - 1) {
                b.pb(a[i + 1][j]);
            }
            if (j) {
                b.pb(a[i][j - 1]);
            }
            if (j < n - 1) {
                b.pb(a[i][j + 1]);
            }
            for (auto &x : b) {
                arr.pb(x + d);
                arr.pb(x - d);
            }
            ll v = -1, dif = 1e9;
            for (auto &x : arr) {
                bool f = 1;
                for (auto &y : b) {
                    if (abs(x - y) < d) {
                        f = 0;
                        break;
                    }
                }
                if (f) {
                    if (abs(a[i][j] - x) < dif) {
                        dif = abs(a[i][j] - x);
                        v = x;
                    }
                }
            }
            if ((i + j) % 2) {
                odd[i][j] = v;
                oss += dif;
            }
            else {
                eve[i][j] = v;
                ess += dif;
            }
        }
    }
    if (oss > n * n * d / 2) {
        swap(odd, eve);
        swap(oss, ess);
    }
    assert(oss <= (int)(n * n * d / 2));
    for (auto &i : odd) {
        for (auto &j : i) {
            cout << j << " ";
        }
        cout << "\n";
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
