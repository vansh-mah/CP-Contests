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
    function<int(int, int)> query = [&](int _x, int _y) {
        cout << "? " << _x << " " << _y << "\n";
        cout.flush();
        int _v;
        cin >> _v;
        return _v;
    };
    function<void(int, int)> anss = [&](int _x, int _y) {
        cout << "! " << _x << " " << _y << "\n";
        cout.flush();
        return;
    };
    int n, m, x = -1, y = -1;
    cin >> n >> m;
    int q = 3, d1 = query(1, 1), d2 = query(1, m), d3 = query(n, 1);
    if (d1 + d3 + 1 >= n) {
        if (d1 > d3) {
            int v = d1 - d3;
            if ((n + v - 1) % 2 == 0) {
                int tx = (n + v - 1) / 2 + 1, ty = d1 - tx + 2;
                if (!query(tx, ty)) {
                    x = tx, y = ty;
                }
            }
        }
        else {
            int v = d3 - d1;
            if ((n + v - 1) % 2 == 0) {
                int tx = n - (n + v - 1) / 2, ty = d1 - tx + 2;
                if (!query(tx, ty)) {
                    x = tx, y = ty;
                }
            }
        }
    }
    if (x == -1) {
        if (d1 > d2) {
            int v = d1 - d2;
            if ((v + m - 1) % 2 == 0) {
                y = (v + m - 1) / 2 + 1, x = d1 - y + 2;
            }
        }
        else {
            int v = d2 - d1;
            if ((v + m - 1) % 2 == 0) {
                y = m - (v + m - 1) / 2, x = d1 - y + 2;
            }
        }
    }
    anss(x, y);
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
