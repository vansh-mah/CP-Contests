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

bool pos(vi b, vvi a) {
    int n = a[0].size(), k = a.size();
    rep(i, 0, k - 1) {
        int ind = -1;
        rep(j, 0, n - 1) {
            if (b[j] == a[i][0]) {
                ind = j;
                break;
            }
        }
        if (ind == -1) {
            continue;
        }
        vi t = b;
        irep(j, ind, 1) {
            t[j] = t[j - 1];
        }
        t[0] = a[i][0];
        rep(j, 0, n - 1) {
            if (t[j] != a[i][j]) {
                return 0;
            }
        }
    }
    return 1;
}

vi build(vi a, int l) {
    int last = a[0];
    rep(i, 0, l - 1) {
        a[i] = a[i + 1];
    }
    a[l] = last;
    return a;
}

void solve() {
    int n, k;
    cin >> n >> k;
    vvi a(k, vi(n));
    for (auto &x : a) {
        for (auto &y : x) {
            cin >> y;
        }
    }
    if (k == 1) {
        cout << "YES";
        return;
    }
    irep(i, n - 1, 0) {
        if (a[0][i] != a[1][i]) {
            if (pos(build(a[0], i), a) || pos(build(a[1], i), a)) {
                cout << "YES";
                return;
            }
            break;
        }
    }
    cout << "NO";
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
