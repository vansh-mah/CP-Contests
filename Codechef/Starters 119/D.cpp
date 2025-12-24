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

int getc(ll x, ll y) {
    if (x == 1) {
        return 1;
    }
    int ret = 0;
    ll t = x;
    while (t > 1) {
        ll g = gcd(t, y);
        if (g == 1) {
            return -1;
        }
        t /= g;
        if (gcd(y / g, x) > 1) {
            return -1;
        }
        ret++;
    }
    return ret;
}

void solve() {
    ll x, q, p;
    cin >> x >> q;
    vl a;
    vl ff(65, 0);
    for (ll i = 2; i * i <= x; i++) {
        if (x % i == 0) {
            ll ct = getc(i, x / i);
            if (ct != -1) {
                ff[ct]++;
            }
            if (i * i != x) {
                ct = getc(x / i, i);
                if (ct != -1) {
                    ff[ct]++;
                }
            }
        }
    }
    while (q--) {
        cin >> p;
        cout << 1 + (p - 1 < 65 ? ff[p - 1] : 0) << "\n";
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
        cout << "\n";
    }
}
