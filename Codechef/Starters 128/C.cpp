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

const int nx = 4e5;
ll fact[nx + 5], inv_fact[nx + 5];

ll ncr(int n, int r) {
    if (n < 0 || r < 0 || n < r) {
        return 0;
    }
    return (fact[n] * ((inv_fact[r] * inv_fact[n - r]) % M)) % M;
}

void solve() {
    int n, m, k;
    cin >> n >> m >> k;
    ll ans = 0, w = exppow(m, n);
    rep(i, 1, n) {
        w = fracmod(w, m);
        ans = (ans + ((exppow(m - 1, min(i - 1, k - 1)) * w) % M)) % M;
        cout << ans << " ";
        continue;
        int rem = i - 1;
        ll v = 0;
        rep(j, 0, min(k - 1, rem)) {
            ll t = (exppow(k - 1, rem - j) * ((exppow(m - k, j) * ncr(rem, j)) % M)) % M;
            v = (v + t) % M;
        }
        ans = (ans + (v * w) % M) % M;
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

    fact[0] = inv_fact[0] = 1;
    rep(i, 1, nx) {
        fact[i] = (fact[i - 1] * i) % M;
        inv_fact[i] = fracmod(1, fact[i]);
    }

    int tt = 1;
    cin >> tt;
    for (int TT = 1; TT <= tt; TT++) {
        solve();
        cout << "\n";
    }
}
