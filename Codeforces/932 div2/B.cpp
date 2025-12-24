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

void solve() {
    int n;
    cin >> n;
    vi a(n), ct(n, 0);
    int z = 0;
    rep(i, 0, n - 1) {
        cin >> a[i];
        ct[a[i]]++;
    }
    int v = -1;
    rep(i, 0, n - 1) {
        if (!ct[i]) {
            v = i;
            break;
        }
    }
    if (v == -1) {
        cout << -1;
        return;
    }
    vpi ans;
    vi arr(n, 0);
    int cur = 0;
    ans.pb({1, -1});
    rep(i, 0, n - 1) {
        arr[a[i]]++;
        if (a[i] < v && arr[a[i]] == 1) {
            cur++;
        }
        if (cur == v) {
            cur = 0;
            arr.assign(n, 0);
            ans.back().second = i + 1;
            ans.pb({i + 2, -1});
        }
    }
    if (ans.size() == 1) {
        cout << -1;
        return;
    }
    if (ans.back().first == n + 2) {
        ans.pr();
    }
    if (ans.back().second == -1) {
        ans.pr();
        ans.back().second = n;
    }
    if (ans.size() == 1) {
        cout << -1;
        return;
    }
    cout << ans.size();
    for (auto &x : ans) {
        cout << "\n" << x.first << " " << x.second;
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
