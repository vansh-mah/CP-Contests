#include <bits/stdc++.h>

using namespace std;

#define ll long long
#define INF 1e18
#define pb push_back()
#define pr pop_back()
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
ll M = 1e9 + 7;

int a[200005], t[200005];
vvi adj;
vb vis;
map
ll ans;
int ind;

void dfs(int u)
{
    t[ind++] = a[u];
    vis[u] = 1;
    for (auto v : adj[u])
        if (!vis[v])
            dfs(v);
    ind--;
    return;
}

void solve()
{
    int n, m, k;
    cin >> n >> m >> k;
    rep(i, 1, n) cin >> a[i];
    adj.resize(n + 1);
    rep(i, 1, m)
    {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    vis.resize(n + 1, 0);
    ans = -INF;
    rep(i, 1, n)
    {
        if (vis[i])
            continue;
        ind = 0;
        vi t;
        dfs(i);
        if (t.size() < k)
            continue;
        sort(t.begin(), t.end());
        ans = min(ans, getmin(t));
    }
    if (ans == -INF)
        ans = -1;
    cout << ans;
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

    int t;
    cin >> t;
    for (int T = 1; T <= t; T++)
    {
        solve();
        cout << "\n";
    }
}
