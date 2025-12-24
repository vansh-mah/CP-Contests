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
#define INF 1e18
ll M = 1e9 + 7;

void solve()
{
    int n;
    cin >> n;
    vvi a(n, vi(3));
    rep(i, 0, n - 1) cin >> a[i][0] >> a[i][1] >> a[i][2];
    int tot = 0;
    rep(i, 0, n - 1) tot += a[i][2];
    vl dp(tot + 1, INF);
    dp[0] = 0;
    rep(i, 0, n - 1)
    {
        int z = a[i][2];
        ll x = max(0, (a[i][0] + a[i][1] + 1) / 2 - a[i][0]);
        irep(j, tot, z) dp[j] = min(dp[j], x + dp[j - z]);
    }
    ll ans = INF;
    rep(i, (tot + 1) / 2, tot) ans = min(ans, dp[i]);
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