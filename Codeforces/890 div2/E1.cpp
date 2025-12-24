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

using namespace std;

#define ll long long
#define rep(a, b, c) for (int(a) = (b); (a) < (c); ++(a))
#define irep(a, b, c) for (int(a) = (b); (a) >= (c); --(a))

ll M = 1000000007;
vector<vector<int>> adjlist;
vector<int> subtree;
ll ans;

ll dpmax(vector<int> arr)
{
    int n = arr.size();
    int sum = 0, tsum;
    rep(i, 0, n) sum += arr[i];
    tsum = sum;
    sum /= 2;
    vector<vector<bool>> dp(n + 1, vector<bool>(sum + 1));
    dp[0][0] = 1;
    rep(i, 1, sum + 1)
        dp[0][i] = 0;
    rep(i, 1, n + 1)
    {
        rep(j, 0, sum + 1)
        {
            dp[i][j] = dp[i - 1][j];
            if (j - arr[i - 1] >= 0)
                dp[i][j] = dp[i][j] | dp[i - 1][j - arr[i - 1]];
        }
    }
    ll maxi = 0;
    rep(i, 1, sum + 1) if (dp[n][i]) maxi = max(maxi, 1ll * i * (tsum - i));
    return maxi;
}

void dfs(int u, int p)
{
    subtree[u] = 1;
    vector<int> a;
    for (auto v : adjlist[u])
    {
        if (v == p)
            continue;
        dfs(v, u);
        subtree[u] += subtree[v];
        a.push_back(subtree[v]);
    }
    if (a.size() < 2)
        return;
    ans += dpmax(a);
    return;
}

void solve(int T)
{
    int n;
    cin >> n;
    adjlist.resize(n);
    subtree.resize(n);
    ans = 0;
    rep(i, 0, n - 1)
    {
        int x;
        cin >> x;
        x--;
        adjlist[i + 1].push_back(x);
        adjlist[x].push_back(i + 1);
    }
    dfs(0, -1);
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
        solve(T);
        cout << "\n";
    }
}