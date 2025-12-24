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

vi a;

bool check(int m, int k) {
    for (int i = 0; i < k; i++) {
        int t = a[i] % m;
        for (int j = i; j < a.size(); j += k) {
            if (a[j] % m != t) {
                return 0;
            }
        }
    }
    return 1;
}

int foo(int k) {
    int n = a.size(), v = -1;
    for (int i = 0; i < k; i++) {
        int mx = -1, mn = n + 1;
        for (int j = i; j < n; j += k) {
            mx = max(mx, a[j]);
            mn = min(mn, a[j]);
        }
        if (mx > mn) {
            v = mx - mn;
        }
    }
    if (v == -1) {
        return 1;
    }
    rep(i, 1, sqrt(v)) {
        if (v % i == 0) {
            if (i > 1 && check(i, k)) {
                return 1;
            }
            if (i * i != v && v / i > 1 && check(v / i, k)) {
                return 1;
            }
        }
    }
    return 0;
}

void solve() {
    int n;
    cin >> n;
    a.resize(n);
    for (auto &x : a) {
        cin >> x;
    }
    int ret = 0;
    for (int i = 1; i <= sqrt(n); i++) {
        if (n % i == 0) {
            ret += foo(i);
            if (i * i != n) {
                ret += foo(n / i);
            }
        }
    }
    cout << ret;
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
