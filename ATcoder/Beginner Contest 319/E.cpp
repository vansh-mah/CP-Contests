#include <bits/stdc++.h>

using namespace std;

#define ll long long
#define INF 1e9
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

struct Node {
    int t;
    ll s, g;
};

void solve()
{
    int n;
    cin >> n;
    vvi adj(n + 1);
    vector<Node> nodes(n + 1);
    ll maxenemy = 0;
    rep(i, 2, n)
    {
        int p, t, s, g;
        cin >> p >> t >> s >> g;
        nodes[i].t = t;
        nodes[i].s = s;
        nodes[i].g = g;
        adj[p].push_back(i);
        if (t == 1)
            maxenemy = max(maxenemy, (ll)s);
    }
    int dun = 1;
    priority_queue < pi, vpi, greater<pi>> enemy;
    queue<int> healer;
    for (auto v : adj[1])
    {
        if (nodes[v].t == 1)
            enemy.push({nodes[v].s, v});
        else
            healer.push(v);
    }
    ll hero = 1;
    while (healer.size() || enemy.size())
    {
        bool def = 0;
        if (enemy.size())
        {
            int u = enemy.top().second;
            if (hero >= nodes[u].s)
            {
                enemy.pop();
                hero += nodes[u].g;
                dun++;
                for (auto v : adj[u])
                {
                    if (nodes[v].t == 1)
                        enemy.push({nodes[v].s, v});
                    else
                        healer.push(v);
                }
                def = 1;
            }
        }
        if (def)
            continue;
        if (!healer.size())
        {
            cout << "No";
            return;
        }
        dun++;
        int u = healer.front();
        healer.pop();
        hero *= nodes[u].g;
        dun++;
        for (auto v : adj[u])
        {
            if (nodes[v].t == 1)
                enemy.push({nodes[v].s, v});
            else
                healer.push(v);
        }
        if (hero >= maxenemy)
        {
            cout << "Yes";
            return;
        }
    }
    if (dun == n)
        cout << "Yes";
    else
        cout << "No";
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
    t = 1;
    for (int T = 1; T <= t; T++)
    {
        solve();
        cout << "\n";
    }
}
