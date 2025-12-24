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

void solve() {
    int n, m;
    cin >> n;
    vl a(n + 2);
    a[0] = -INF;
    a[n + 1] = INF;
    vvi l(25, vi(n + 2)), r(25, vi(n + 2));
    rep(i, 1, n) {
        cin >> a[i];
    }
    rep(i, 2, n) {
        if (a[i] - a[i - 1] < a[i + 1] - a[i]) {
            l[0][i] = 1;
        }
        else {
            l[0][i] = a[i] - a[i - 1];
        }
    }
    rep(j, 1, 24) {
        rep(i, 2, n) {
            if (i - (1 << j) >= 1) {
                l[j][i] = l[j - 1][i] + l[j - 1][i - (1 << (j - 1))];
            }
        }
    }
    irep(i, n - 1, 1) {
        if (a[i + 1] - a[i] < a[i] - a[i - 1]) {
            r[0][i] = 1;
        }
        else {
            r[0][i] = a[i + 1] - a[i];
        }
    }
    rep(j, 1, 24) {
        irep(i, n - 1, 1) {
            if (i + (1 << j) <= n) {
                r[j][i] = r[j - 1][i] + r[j - 1][i + (1 << (j - 1))];
            }
        }
    }
    cin >> m;
    while (m--) {
        ll x, y, d, ans = 0;
        cin >> x >> y;
        d = abs(x - y);
        if (x < y) {
            irep(j, 24, 0) {
                if ((1 << j)&d) {
                    ans += r[j][x];
                    x += (1 << j);
                }
            }
        }
        else {
            irep(j, 24, 0) {
                if ((1 << j)&d) {
                    ans += l[j][x];
                    x -= (1 << j);
                }
            }
        }
        cout << ans << "\n";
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
        // cout << "\n";
    }
}
