#include <bits/stdc++.h>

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

vi bfs(vvi &adj, int s)
{
    int n = adj.size();
    vi d(n, -1);
    queue<int> q;
    q.push(s);
    d[s] = 0;
    while (q.size())
    {
        int u = q.front();
        q.pop();
        for (auto v : adj[u])
        {
            if (d[v] == -1)
            {
                d[v] = d[u] + 1;
                q.push(v);
            }
        }
    }
    return d;
}

void solve()
{
    int n, a, b, u, v;
    cin >> n >> a >> b;
    a--, b--;
    vvi adj(n);
    vi d(n, 0);
    rep(i, 1, n)
    {
        cin >> u >> v;
        u--, v--;
        d[u]++;
        d[v]++;
        adj[u].pb(v);
        adj[v].pb(u);
    }

    // if same start position then caught
    if (a == b)
    {
        cout << "NO";
        return;
    }

    // find cycle
    queue<int> q;
    set<int> cycle;
    rep(i, 0, n - 1)
    {
        cycle.insert(i);
        if (d[i] == 1)
            q.push(i);
    }
    while (q.size())
    {
        u = q.front();
        q.pop();
        cycle.erase(u);
        for (auto i : adj[u])
        {
            d[i]--;
            if (d[i] == 1)
                q.push(i);
        }
    }

    //if already in cycle then win
    if (cycle.find(b) != cycle.end())
    {
        cout << "YES";
        return;
    }

    //otherwise unique entry point in cycle and need to reach entry point
    //before police can
    vi dista = bfs(adj, a), distb = bfs(adj, b);
    int ep = *cycle.begin();
    for (auto &itr : cycle)
        if (distb[itr] < distb[ep])
            ep = itr;
    if (distb[ep] < dista[ep])
        cout << "YES";
    else
        cout << "NO";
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
