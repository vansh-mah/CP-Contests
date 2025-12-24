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
#define vpi vector<pair<int, int>>
#define pi pair<int, int>
#define vi vector<int>
#define vvi vector<vector<int>>
#define ll long long
#define INF 1e9
ll M = 1e9 + 7;

int n, m;
vpi adjlist[11];
int dp[2048][11];

int rec(int x, int u)
{
    if (dp[x][u] != -1)
        return dp[x][u];
    dp[x][u] = 0;
    rep(i, 0, n - 1)
    {
        if ((1 << i) & x)
        {
            for (auto v : adjlist[i])
            {
                if (v.first == u)
                {
                    dp[x][u] = max(dp[x][u], v.second + rec(x ^ (1 << u), i));
                    break;
                }
            }
        }
    }
    return dp[x][u];
}

void solve()
{
    cin >> n >> m;
    rep(i, 0, m - 1)
    {
        int u, v, c;
        cin >> u >> v >> c;
        u--;
        v--;
        adjlist[u].push_back({v, c});
        adjlist[v].push_back({u, c});
    }
    int ans = 0;
    rep(i, 0, 2047) rep(j, 0, 10) dp[i][j] = -1;
    rep(i, 0, n - 1) dp[1 << i][i] = 0;
    rep(i, 1, (1 << n) - 1) rep(j, 0, n - 1) if ((1 << j) & i) ans = max(ans, rec(i, j));
    cout << ans;
}

int main()
{
    cin.sync_with_stdio(false);
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int t;
    t = 1;
    for (int T = 1; T <= t; T++)
    {
        solve();
        cout << "\n";
    }
}