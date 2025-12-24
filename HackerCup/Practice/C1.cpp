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
#define INF 1e9
ll M = 1e9 + 7;

ll a[51];
vvi adj;

ll dfs(int u, int p)
{
    ll ret = 0;
    for (auto v : adj[u])
        if (v != p)
            ret = max(ret, dfs(v, u));
    return ret + a[u];
}

void solve(int T)
{
    int n;
    cin >> n;
    adj.clear();
    adj.resize(n + 1);
    rep(i, 1, n) cin >> a[i];
    rep(i, 1, n - 1)
    {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    vl t;
    for (auto v : adj[1])
        t.push_back(dfs(v, 1));
    sort(t.begin(), t.end(), greater<ll>());
    ll ans = a[1];
    if (t.size())
        ans += t[0];
    if (t.size() > 1)
        ans += t[1];
    cout << ans;
}

int main()
{
    cin.sync_with_stdio(false);
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    freopen("input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);

    int t;
    cin >> t;
    for (int T = 1; T <= t; T++)
    {
        cout << "Case #" << T << ": ";
        solve(T);
        cout << "\n";
    }
}
