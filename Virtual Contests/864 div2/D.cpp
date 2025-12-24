#include <bits/stdc++.h>

#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace __gnu_pbds;
#define ordered_set tree<int, null_type,less<int>, rb_tree_tag,tree_order_statistics_node_update>

using namespace std;
#define ll long long
#define ull unsigned long long
#define INF 1e9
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

int a[100005], sz[100005], p[100005];
ll dp[100005];
vvi adj;
vector<set<pi>> ch;

void dfs(int u, int pp = -1)
{
    p[u] = pp;
    dp[u] = a[u];
    sz[u] = 1;
    for (auto v : adj[u])
    {
        if (v != pp)
        {
            dfs(v, u);
            dp[u] += dp[v];
            sz[u] += sz[v];
            ch[u].insert({ -sz[v], v});
        }
    }
}

void solve()
{
    int n, m;
    cin >> n >> m;
    rep(i, 1, n) cin >> a[i];
    ch.resize(n + 1);
    adj.resize(n + 1);
    rep(i, 1, n - 1)
    {
        int u, v;
        cin >> u >> v;
        adj[u].pb(v);
        adj[v].pb(u);
    }
    dfs(1);
    rep(i, 1, m)
    {
        int t, u;
        cin >> t >> u;
        if (t == 1)
            cout << dp[u] << "\n";
        else if (ch[u].size())
        {
            int pp = p[u];
            pi x = *ch[u].begin();
            int v = x.second;
            ch[pp].erase({ -sz[u], u});
            ch[u].erase({ -sz[v], v});
            sz[u] -= sz[v];
            dp[u] -= dp[v];
            sz[v] += sz[u];
            dp[v] += dp[u];
            ch[pp].insert({ -sz[v], v});
            ch[v].insert({ -sz[u], u});
            p[v] = pp;
            p[u] = v;
        }
    }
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

    int tt = 1;
    // cin >> tt;
    for (int TT = 1; TT <= tt; TT++)
    {
        solve();
        cout << "\n";
    }
}
