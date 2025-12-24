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
    int a, b, c;
    cin >> a >> b >> c;
    if (c - 1 != a) {
        cout << -1;
        return;
    }
    int x = 0, y = 0, z = 0, h = 0;
    if (a) {
        a--;
        x++;
    }
    else if (b) {
        b--;
        y++;
    }
    else {
        c--;
        z++;
    }
    while (x || y || z) {
        h++;
        int nx = 0, ny = 0, nz = 0;
        if (x) {
            int req = 2 * x;
            int v = min(a, req);
            nx += v;
            a -= v;
            req -= v;
            v = min(b, req);
            ny += v;
            b -= v;
            req -= v;
            v = min(req, c);
            nz += v;
            c -= v;
            req -= v;
            if (req) {
                cout << -1;
                return;
            }
        }
        if (y) {
            int req = y;
            int v = min(a, req);
            nx += v;
            a -= v;
            req -= v;
            v = min(b, req);
            ny += v;
            b -= v;
            req -= v;
            v = min(req, c);
            nz += v;
            c -= v;
            req -= v;
            if (req) {
                cout << -1;
                return;
            }
        }
        swap(x, nx);
        swap(y, ny);
        swap(z, nz);
    }
    cout << h - 1;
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
