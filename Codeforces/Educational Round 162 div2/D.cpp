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
    cin >> n;
    vl a(n + 5), s(n + 5, 0), ans(n + 5), pc(n + 5, 0), sc(n + 5, n + 1);
    rep(i, 1, n) {
        cin >> a[i];
        s[i] = s[i - 1] + a[i];
    }
    rep(i, 2, n) {
        if (a[i] != a[i - 1]) {
            pc[i] = i - 1;
        }
        else {
            pc[i] = pc[i - 1];
        }
    }
    irep(i, n - 1, 1) {
        if (a[i] != a[i + 1]) {
            sc[i] = i + 1;
        }
        else {
            sc[i] = sc[i + 1];
        }
    }
    rep(i, 1, n) {
        if ((i > 1 && a[i] < a[i - 1] || i < n && a[i] < a[i + 1])) {
            ans[i] = 1;
            continue;
        }
        ll v = 1e9, l = 1, r = i - 1, mid, ind = 1e9;
        while (l <= r) {
            mid = (l + r) / 2;
            if (s[i - 1] - s[mid - 1] > a[i]) {
                ind = mid;
                l = mid + 1;
            }
            else {
                r = mid - 1;
            }
        }
        if (ind != 1e9) {
            ind = min(ind, pc[i - 1]);
            if (ind) {
                v = min(v, i - ind);
            }
        }
        l = i + 1, r = n, mid, ind = 1e9;
        while (l <= r) {
            mid = (l + r) / 2;
            if (s[mid] - s[i] > a[i]) {
                ind = mid;
                r = mid - 1;
            }
            else {
                l = mid + 1;
            }
        }
        if (ind != 1e9) {
            ind = max(ind, sc[i + 1]);
            if (ind != n + 1) {
                v = min(v, ind - i);
            }
        }
        if (v == 1e9) {
            v = -1;
        }
        ans[i] = v;
    }
    rep(i, 1, n) {
        cout << ans[i] << " ";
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
