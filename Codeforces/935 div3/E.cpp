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
    int n, x;
    cin >> n >> x;
    vi a(n + 5);
    int ind = -1;
    rep(i, 1, n) {
        cin >> a[i];
        if (a[i] == x) {
            ind = i;
        }
    }
    vb vis(n + 5, 0);
    int l = 1, r = n + 1;
    while (r - l > 1) {
        int m = (l + r) / 2;
        vis[m] = 1;
        if (a[m] <= x) {
            l = m;
        }
        else {
            r = m;
        }
    }
    if (a[l] == x) {
        cout << 0;
    }
    else if (!vis[ind] || a[l] <= x) {
        cout << 1 << "\n" << l << " " << ind;
        swap(a[l], a[ind]);
    }
    else {
        rep(i, 1, n) {
            if (!vis[i] && a[i] <= x) {
                cout << 2 << "\n" << i << " " << ind << "\n" << i << " " << l;
                swap(a[i], a[ind]);
                swap(a[i], a[l]);
                break;
            }
        }
    }
    l = 1, r = n + 1;
    while (r - l > 1) {
        int m = (l + r) / 2;
        if (a[m] <= x) {
            l = m;
        }
        else {
            r = m;
        }
    }
    assert(a[l] == x);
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
