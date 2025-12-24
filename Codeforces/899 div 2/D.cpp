#include <bits/stdc++.h>

#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace __gnu_pbds;
#define ordered_set tree<int, null_type,less<int>, rb_tree_tag,tree_order_statistics_node_update>

using namespace std;
#define ll long long
#define ull unsigned long long
#define INF 2e9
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
ll M = 1e9 + 7;

int a[200001], sz[200001];
ll dp[200001], ans[200001];
vvi adj;

void dfs1(int u, int p = -1)
{
    sz[u] = 1;
    dp[u] = 0;
    for (auto v : adj[u])
        if (v != p)
        {
            dfs1(v, u);
            sz[u] += sz[v];
            dp[u] += dp[v] + 1ll * sz[v] * (a[u] ^ a[v]);
        }
}

void dfs2(int u, int p = -1)
{
    ll x, y, z, w;
    if (p != -1)
    {
        x = dp[u];
        y = dp[p];
        z = sz[u];
        w = sz[p];
        dp[p] -= dp[u] + 1ll * sz[u] * (a[u] ^ a[p]);
        sz[p] -= sz[u];
        sz[u] += sz[p];
        dp[u] += dp[p] + 1ll * sz[p] * (a[u] ^ a[p]);
    }
    ans[u] = dp[u];
    for (auto v : adj[u])
        if (v != p)
            dfs2(v, u);
    if (p != -1)
    {
        dp[u] = x;
        dp[p] = y;
        sz[u] = z;
        sz[p] = w;
    }
}

void solve()
{
    adj.clear();
    int n;
    cin >> n;
    rep(i, 0, n - 1) cin >> a[i];
    adj.resize(n);
    rep(i, 1, n - 1)
    {
        int u, v;
        cin >> u >> v;
        u--, v--;
        adj[u].pb(v);
        adj[v].pb(u);
    }
    dfs1(0);
    dfs2(0);
    rep(i, 0, n - 1) cout << ans[i] << " ";
}

int main()
{
    cin.sync_with_stdio(false);
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

#ifndef ONLINE_JUDGE
    freopen("input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);
#endif

    int tt;
    cin >> tt;
    for (int TT = 1; TT <= tt; TT++)
    {
        solve();
        cout << "\n";
    }
}
