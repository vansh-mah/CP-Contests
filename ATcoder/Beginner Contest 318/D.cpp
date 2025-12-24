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
#define INF 1e18
ll M = 1e9 + 7;

vl dp(1 << 16);
ll a[16][16];
int n;

ll rec(int mask)
{
    if (dp[mask] != -INF)
        return dp[mask];
    rep(i, 0, n - 1)
    {
        if ((1 << i) & mask)
        {
            rep(j, 0, n - 1)
            {
                if (i == j)
                    continue;
                if ((1 << j) & mask)
                {
                    int nmask = mask ^ (1 << i);
                    nmask = nmask ^ (1 << j);
                    dp[mask] = max(dp[mask], a[i][j] + rec(nmask));
                }
            }
        }
    }
    return dp[mask];
}

void solve()
{
    cin >> n;
    rep(i, 0, n - 1)
    {
        a[i][i] = 0;
        rep(j, i + 1, n - 1)
        {
            cin >> a[i][j];
            a[j][i] = a[i][j];
        }
    }
    dp.assign(1 << 16, -INF);
    dp[0] = 0;
    rep(i, 0, n - 1) dp[1 << i] = 0;
    ll ans = rec((1 << n) - 1);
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
