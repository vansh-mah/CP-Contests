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

#define rep(a, b, c) for (int(a) = (b); (a) < (c); ++(a))
#define irep(a, b, c) for (int(a) = (b); (a) >= (c); --(a))
#define vpl vector<pair<long long, long long>>
#define pl pair<long long, long long>
#define vl vector<long long>
#define vpi vector<pair<int, int>>
#define pi pair<int, int>
#define vi vector<int>
#define vvi vector<vector<int>>
#define vvl vector<vector<long long>>
#define ll long long
#define INF 1e9

int a[505], dp[505][505];

void solve()
{
    int n;
    cin >> n;
    rep(i, 1, n + 1) cin >> a[i];
    a[n + 1] = INF;
    rep(i, 0, n + 2) rep(j, 0, n + 2) dp[i][j] = -INF;
    dp[1][0] = 1;
    rep(i, 2, n + 2) dp[i][1] = 1;
    rep(i, 2, n + 2) rep(j, 0, i + 1) rep(k, 1, i)
    {
        if (a[i] > a[k])
        {
            if (i == k + 1)
                dp[i][j] = max(dp[i][j], dp[k][j] + 1);
            else if (j)
                dp[i][j] = max(dp[i][j], dp[k][j - 1] + 1);
        }
    }
    rep(i, 1, n + 1)
    {
        dp[n + 1][i] = max(dp[n + 1][i], dp[n + 1][i - 1]);
        cout << n + 1 - dp[n + 1][i] << " ";
    }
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
        solve();
        cout << "\n";
    }
}