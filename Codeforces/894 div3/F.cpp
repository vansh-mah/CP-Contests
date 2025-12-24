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

int a[101];

bitset<1000001> dp;

void subsum(int n)
{
    dp.reset();
    dp[0] = 1;
    rep(i, 1, n) dp = dp | (dp << a[i]);
}

int getmax(int x)
{
    irep(i, x, 1) if (dp[i]) return i;
    return 0;
}

void solve()
{
    int n, w, f;
    cin >> w >> f >> n;
    int s = 0;
    rep(i, 1, n)
    {
        cin >> a[i];
        s += a[i];
    }
    subsum(n);
    int l = 1, r = s, mid, ans = INF;
    while (l <= r)
    {
        mid = (l + r) / 2;
        int x = min(1ll * s, 1ll * w * mid), y = min(1ll * s, 1ll * f * mid);
        x = getmax(x);
        if (y >= s - x)
        {
            ans = mid;
            r = mid - 1;
        }
        else
            l = mid + 1;
    }
    cout << ans;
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