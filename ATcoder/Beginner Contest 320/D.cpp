
#include <bits/stdc++.h>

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
ll M = 1e9 + 7;

vvl pos;
vvvi adj;
vb vis, bad;

void dfs2(int u)
{
    bad[u] = 1;
    for (auto x : adj[u])
        dfs2(x[0]);
}

void dfs(int u)
{
    vis[u] = 1;
    for (auto x : adj[u])
    {
        int v = x[0];
        if (!vis[v])
        {
            pos[v][0] = pos[u][0] + x[1];
            pos[v][1] = pos[u][1] + x[2];
            dfs(v);
        }
        else if (!bad[v] && (pos[v][0] != pos[u][0] + x[1] || pos[v][1] != pos[u][1] + x[2]))
            dfs2(v);
    }
}

void solve()
{
    int n, m;
    cin >> n >> m;
    pos.assign(n, vl(2, -INF));
    adj.resize(n);
    vis.assign(n, 0);
    bad.assign(n, 0);
    vvi a(m, vi(4));
    rep(i, 0, m - 1) rep(j, 0, 3) cin >> a[i][j];
    rep(i, 0, m - 1)
    {
        adj[a[i][0] - 1].pb({a[i][1] - 1, a[i][2], a[i][3]});
        adj[a[i][1] - 1].pb({a[i][0] - 1, -a[i][2], -a[i][3]});
    }
    pos[0] = {0, 0};
    dfs(0);
    rep(i, 0, n - 1)
    {
        if (pos[i][0] == -INF || bad[i])
            cout << "undecidable\n";
        else
            cout << pos[i][0] << " " << pos[i][1] << "\n";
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

    int tt;
    tt = 1;
    for (int TT = 1; TT <= tt; TT++)
    {
        solve();
        cout << "\n";
    }
}
