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
ll M = 998244353;

void solve()
{
    int n, m;
    cin >> n >> m;
    vvvi adj(n);
    rep(i, 0, m - 1)
    {
        int u, v, x, y;
        cin >> u >> v >> x >> y;
        u--, v--;
        adj[v].pb({u, x, y});
    }
    vpi s(n, { -1, 1});
    queue<vi> q;
    s[n - 1] = {0, 0};
    q.push({n - 1, 0, 0});
    while (q.size())
    {
        vi t = q.front();
        q.pop();
        int u = t[0], b = t[1], c = t[2];
        if (b == s[u].first && c == s[u].second)
        {
            for (auto &x : adj[u])
            {
                int v = x[0];
                double f = 1.0 * s[v].first / s[v].second;
                double p = 1.0 * (x[1] + b) / (x[2] + c);
                if (p > f || (p == f && s[v].first < x[1] + b))
                {
                    s[v] = {x[1] + b, x[2] + c};
                    q.push({v, s[v].first, s[v].second});
                }
            }
        }
    }
    double ans = 1.0 * s[0].first / s[0].second;
    cout << fixed << setprecision(12) << ans;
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
