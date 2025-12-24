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

ll a[7], p[7];

void solve() {
    ll ss = 0, s = 0;
    rep(i, 1, 5) {
        cin >> a[i];
        ss += i * a[i];
        s += a[i];
    }
    rep(i, 1, 5) {
        cin >> p[i];
    }
    auto foo = [&](ll b) -> bool{
        ll c = 3 * s - ss;
        ll x = b / p[4], y;
        int l = 11;
        while (x >= 0 && l--) {
            y = (b - p[4] * x) / p[5];
            if (x + 2 * y >= c) {
                return 1;
            }
            x--;
        }
        y = b / p[5];
        l = 11;
        while (y >= 0 && l--) {
            x = (b - p[5] * y) / p[4];
            if (x + 2 * y >= c) {
                return 1;
            }
            y--;
        }
        return 0;
    };
    ll l = 0, r = 1e18, mid, ans;
    while (l <= r) {
        mid = l + (r - l) / 2;
        if (foo(mid)) {
            ans = mid;
            r = mid - 1;
        }
        else {
            l = mid + 1;
        }
    }
    cout << ans;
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
