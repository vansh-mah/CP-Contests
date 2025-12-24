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
    int n, x = 1, y = 1;
    map<string, int> arr, brr;
    cin >> n;
    vpi a(n);
    rep(i, 0, n - 1) {
        string s, p;
        cin >> s >> p;
        if (arr.find(s) == arr.end()) {
            arr[s] = x++;
        }
        if (brr.find(p) == brr.end()) {
            brr[p] = y++;
        }
        a[i] = {arr[s], brr[p]};
    }
    vvi adj(n, vi(n, 0));
    rep(i, 0, n - 1) {
        rep(j, i + 1, n - 1) {
            if (a[i].first == a[j].first || a[i].second == a[j].second) {
                adj[i][j] = adj[j][i] = 1;
            }
        }
    }
    vvi dp(1 << n, vi(n, 0));
    rep(i, 0, n - 1) {
        dp[1 << i][i] = 1;
    }
    int ans = n;
    rep(mask, 1, (1 << n) - 1) {
        rep(u, 0, n - 1) {
            if (!dp[mask][u]) {
                continue;
            }
            ans = min(ans, n - dp[mask][u]);
            rep(v, 0, n - 1) {
                if ((mask & (1 << v)) == 0 && adj[u][v]) {
                    dp[mask ^ (1 << v)][v] = max(dp[mask ^ (1 << v)][v], dp[mask][u] + 1);
                }
            }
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
