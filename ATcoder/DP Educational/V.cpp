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
    int n, m;
    cin >> n >> m;
    vvi adj(n);
    rep(i, 1, n - 1) {
        int u, v;
        cin >> u >> v;
        u--, v--;
        adj[u].pb(v);
        adj[v].pb(u);
    }
    vi dp(n);
    vvi pref(n), suf(n);
    function<void(int, int)> dfs1 = [&](int u, int p) {
        dp[u] = 1;
        pref[u].resize(adj[u].size() + 2, 1);
        suf[u].resize(adj[u].size() + 2, 1);
        sort(adj[u].begin(), adj[u].end());
        rep(j, 0, (int)adj[u].size() - 1) {
            int v = adj[u][j];
            pref[u][j + 1] = pref[u][j];
            if (v != p) {
                dfs1(v, u);
                dp[u] = (1ll * dp[u] * (dp[v] + 1)) % m;
                pref[u][j + 1] = (1ll * pref[u][j + 1] * (dp[v] + 1)) % m;
            }
        }
        irep(j, (int)adj[u].size() - 1, 0) {
            suf[u][j + 1] = suf[u][j + 2];
            int v = adj[u][j];
            if (v != p) {
                suf[u][j + 1] = (1ll * suf[u][j + 1] * (dp[v] + 1)) % m;
            }
        }
    };
    dfs1(0, 0);
    vi xt(n), ans(n);
    function <void(int, int)> dfs2 = [&](int u, int p) {
        int x = dp[u], y = dp[p];
        xt[u] = 1;
        if (p != u) {
            int i = lower_bound(adj[p].begin(), adj[p].end(), u) - adj[p].begin();
            dp[p] = ((1ll * pref[p][i] * suf[p][i + 2]) % m * xt[p]) % m;
            dp[u] = (1ll * dp[u] * (dp[p] + 1)) % m;
            xt[u] = (dp[p] + 1) % m;
        }
        ans[u] = dp[u];
        for (auto &v : adj[u]) {
            if (v != p) {
                dfs2(v, u);
            }
        }
        dp[u] = x, dp[p] = y;
    };
    dfs2(0, 0);
    for (auto &i : ans) {
        cout << i << "\n";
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
    // cin >> tt;
    for (int TT = 1; TT <= tt; TT++) {
        solve();
        cout << "\n";
    }
}
