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

vvi adj;
int ch[200001], pp[200001];
bool a[200001];

void dfs1(int u, int p = -1)
{
    ch[u] = -1;
    if (a[u])
        ch[u] = 0;
    for (auto &v : adj[u])
    {
        if (v != p)
        {
            dfs1(v, u);
            if (ch[v] != -1)
                ch[u] = max(ch[u], 1 + ch[v]);
        }
    }
    if (p != -1)
        adj[u].erase(find(adj[u].begin(), adj[u].end(), p));
    sort(adj[u].begin(), adj[u].end(), [&](const int &x, const int &y) {
        return ch[x] > ch[y];
    });
}

void dfs2(int u, int p = -1)
{
    pp[u] = -1;
    if (p != -1)
    {
        if (a[p])
            pp[u] = 1;
        if (pp[p] != -1)
            pp[u] = max(pp[u], 1 + pp[p]);
        if (adj[p][0] != u && ch[adj[p][0]] != -1)
            pp[u] = max(pp[u], 2 + ch[adj[p][0]]);
        if (adj[p].size() > 1 && adj[p][1] != u && ch[adj[p][1]] != -1)
            pp[u] = max(pp[u], 2 + ch[adj[p][1]]);
    }
    for (auto &v : adj[u])
        dfs2(v, u);
}

void solve()
{
    memset(a, 0, sizeof(a));
    int n, k;
    cin >> n >> k;
    rep(i, 1, k)
    {
        int x;
        cin >> x;
        a[x - 1] = 1;
    }
    adj.clear();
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
    int ans = INT_MAX;
    rep(i, 0, n - 1)
    {
        // cout << pp[i] << " " << ch[i] << "\n";
        if (pp[i] != -1 || ch[i] != -1)
            ans = min(ans, max(pp[i], ch[i]));
    }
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

    int tt = 1;
    cin >> tt;
    for (int TT = 1; TT <= tt; TT++)
    {
        solve();
        cout << "\n";
    }
}
