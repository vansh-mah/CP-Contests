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

ll calc(int u, vector<vector<int>> &mix, vector<ll> &cost, vector<ll> &ans)
{
    if(ans[u]!=-1)
        return ans[u];
    ll ret = 0;
    rep(i, 0, mix[u].size()) ret += calc(mix[u][i], mix, cost, ans);
    ans[u] = min(ret, cost[u]);
    return ans[u];
}

void solve(int T)
{
    int n, m, i, j;
    cin >> n >> m;
    vector<ll> cost(n), ans(n, -1);
    rep(i, 0, n) cin >> cost[i];
    rep(i, 0, m)  
    {
        cin >> j;
        ans[j - 1] = 0;
    }
    vector<vector<int>> mix(n);
    rep(i, 0, n)
    {
        int k;
        cin >> k;
        if(!k)
        {
            if (ans[i] == -1)
                ans[i] = cost[i];
            continue;
        }
        while(k--)
        {
            cin >> j;
            mix[i].push_back(j - 1);
        }
    }
    rep(i, 0, n) ans[i] = calc(i, mix, cost, ans);
    rep(i, 0, n) cout << ans[i] << " ";
}

int main()
{
    cin.sync_with_stdio(false);
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int t;
    cin >> t;
    for (int T = 1; T <= t; T++)
    {
        solve(T);
        cout << "\n";
    }
}