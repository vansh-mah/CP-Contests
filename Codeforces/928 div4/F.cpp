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

int n = 7;
vector<string> a(n);

int foo(int p) {
    rep(i, 0, n - 1) {
        rep(j, 0, n - 1) {
            if ((i + j) % 2 != p) {
                continue;
            }
            if (i > 0 && i < n - 1 && j > 0 && j < n - 1 && a[i][j] == 'B' &&
                    a[i - 1][j - 1] == 'B' && a[i - 1][j + 1] == 'B' &&
                    a[i + 1][j - 1] == 'B' && a[i + 1][j + 1] == 'B') {
                return 100000;
            }
        }
    }
    return 0;
}

int rec(vpi& b, int i, int rem, int p) {
    if (i == b.size() || !rem) {
        return foo(p);
    }
    int ret = rec(b, i + 1, rem, p);
    if (a[b[i].first][b[i].second] == 'B') {
        a[b[i].first][b[i].second] = 'W';
        ret = min(ret, 1 + rec(b, i + 1, rem - 1, p));
        a[b[i].first][b[i].second] = 'B';
    }
    return ret;
}

void solve() {
    for (auto &x : a) {
        cin >> x;
    }
    vpi b, c;
    rep(i, 0, n - 1) {
        rep(j, 0, n - 1) {
            if ((i + j) % 2) {
                b.pb({i, j});
            }
            else {
                c.pb({i, j});
            }
        }
    }
    cout << rec(b, 0, 4, 1) + rec(c, 0, 4, 0);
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
