#include <iostream>
#include <string>
#include <vector>
#include <set>
#include <map>
#include <utility>
#include <algorithm>
#include <math.h>
#include <cmath>
#include <iomanip>
#include <numeric>
#include <queue>
#include <climits>
#include <cfloat>
#include <sstream>
#include <stack>
#include <unordered_set>
#include <unordered_map>
#include <bitset>
#include <random>
#include <chrono>

using namespace std;

#define rep(a, b, c) for (int(a) = (b); (a) <= (c); ++(a))
#define irep(a, b, c) for (int(a) = (b); (a) >= (c); --(a))
#define vpl vector<pair<long long, long long>>
#define pl pair<long long, long long>
#define vl vector<long long>
#define vvl vector<vector<long long>>
#define vpi vector<pair<int, int>>
#define pi pair<int, int>
#define vi vector<int>
#define vvi vector<vector<int>>
#define vvvi vector<vector<vector<int>>>
#define ll long long
#define INF 2e18
ll M = 1e9 + 7;

ll k;
vvi adj;
vl a, dp, degree;

void upd(int u, ll &mval)
{
    mval = max(mval, dp[u] * k + a[u]);
    for (auto v : adj[u])
    {
        ll x = dp[u] + (a[u] > a[v]);
        if (dp[v] < x)
        {
            dp[v] = x;
            upd(v, mval);
        }
    }
    return;
}

void solve()
{
    a.clear();
    adj.clear();
    dp.clear();
    degree.clear();

    int n, m;
    cin >> n >> m >> k;

    a.resize(n + 1);
    adj.resize(n + 1);
    dp.resize(n + 1);
    degree.resize(n + 1, 0);

    rep(i, 1, n) cin >> a[i];
    rep(i, 1, m)
    {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        degree[v]++;
    }

    ll mval = -INF, ans = INF;
    vpl t;
    queue<int> q;
    rep(i, 1, n)
    {
        if (!degree[i])
        {
            mval = max(mval, a[i]);
            t.push_back({a[i], i});
            q.push(i);
            dp[i] = 0;
        }
    }
    while (q.size())
    {
        int u = q.front();
        q.pop();
        for (auto v : adj[u])
        {
            degree[v]--;
            dp[v] = max(dp[v], dp[u] + (a[u] > a[v]));
            if (!degree[v])
            {
                mval = max(mval, dp[v] * k + a[v]);
                q.push(v);
            }
        }
    }
    sort(t.begin(), t.end(), [&](const pl &a, const pl &b)
         {  if(a.first==b.first) return a.second<b.second;
            return a.first<b.first; });
    rep(i, 0, t.size() - 1)
    {
        ans = min(ans, mval - t[i].first);
        dp[t[i].second]++;
        upd(t[i].second, mval);
    }
    cout << ans;
}

int main()
{
    cin.sync_with_stdio(false);
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    // freopen("input.txt", "r", stdin);
    // freopen("output.txt", "w", stdout);

    int t;
    cin >> t;
    for (int T = 1; T <= t; T++)
    {
        solve();
        cout << "\n";
    }
}
