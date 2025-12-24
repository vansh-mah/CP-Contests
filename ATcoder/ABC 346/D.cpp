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
    int n;
    string s;
    cin >> n >> s;
    vi a(n);
    for (auto &i : a) {
        cin >> i;
    }
    vl p0(n + 2, 0), p1(n + 2, 0), s0(n + 2, 0), s1(n + 2, 0);
    rep(i, 1, n) {
        p0[i] = p0[i - 1];
        p1[i] = p1[i - 1];
        if (i % 2) {
            p0[i] += a[i - 1] * (s[i - 1] == '1');
            p1[i] += a[i - 1] * (s[i - 1] == '0');
        }
        else {
            p0[i] += a[i - 1] * (s[i - 1] == '0');
            p1[i] += a[i - 1] * (s[i - 1] == '1');
        }
    }
    irep(i, n, 1) {
        s0[i] = s0[i + 1];
        s1[i] = s1[i + 1];
        if ((n - i + 1) % 2) {
            s0[i] += a[i - 1] * (s[i - 1] == '1');
            s1[i] += a[i - 1] * (s[i - 1] == '0');
        }
        else {
            s0[i] += a[i - 1] * (s[i - 1] == '0');
            s1[i] += a[i - 1] * (s[i - 1] == '1');
        }
    }
    ll ans = INF;
    rep(i, 1, n - 1) {
        if (n % 2) {
            ans = min(ans, min(p0[i] + s1[i + 1], p1[i] + s0[i + 1]));
        }
        else {
            ans = min(ans, min(p0[i] + s0[i + 1], p1[i] + s1[i + 1]));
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
    // cin >> tt;
    for (int TT = 1; TT <= tt; TT++) {
        solve();
        cout << "\n";
    }
}
