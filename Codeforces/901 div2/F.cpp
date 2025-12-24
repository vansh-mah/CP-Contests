#include <bits/stdc++.h>

#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace __gnu_pbds;
#define ordered_set tree<int, null_type,less<int>, rb_tree_tag,tree_order_statistics_node_update>

using namespace std;
#define ll long long
#define ull unsigned long long
#define INF 1e15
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

vvi adj;
vb vis;
vi child;
vector<double> dp;
double p[5001];

void dfs(int u)
{
    vis[u] = 1;
    double val = 0;
    for (auto v : adj[u])
    {
        if (!vis[v])
            dfs(v);
        val = max(val, dp[v] * p[child[u]]);
    }
    cout << u + 1 << " " << val << "\n";
    dp[u] = val;
}

void solve()
{
    adj.clear();
    int n, m;
    cin >> n >> m;
    adj.resize(n);
    dp.resize(n);
    vis.assign(n, 0);
    child.assign(n, 0);
    vis[n - 1] = 1;
    dp[n - 1] = 1;
    rep(i, 0, m - 1)
    {
        int u, v;
        cin >> u >> v;
        u--, v--;
        adj[u].pb(v);
        child[u]++;
    }
    dfs(0);
    cout << fixed << setprecision(11) << dp[0];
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

    p[1] = 1;
    rep(i, 2, 5000)
    {
        p[i] = 0;
        int rem = i;
        while (rem >= 1)
        {
            p[i] += (1.0 - p[i]) / (1.0 * rem);
            rem -= 2;
        }
    }

    int tt;
    cin >> tt;
    for (int TT = 1; TT <= tt; TT++)
    {
        solve();
        cout << "\n";
    }
}
