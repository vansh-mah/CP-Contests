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
    vector<string> a(n + 1);
    rep(i, 1, n)
    {
        cin >> a[i];
        a[i] = "#" + a[i];
    }
    vi plus(n + 2, 0), minus(n + 2, 0);
    int ans = 0;
    rep(i, 1, n)
    {
        vi c, t(n + 2, 0);
        t[0] = plus[0] - minus[0];
        rep(j, 1, n + 1) t[j] = t[j - 1] + plus[j] - minus[j];
        rep(j, 1, n)
        {
            if (a[i][j] == '1' && t[j] % 2 == 0)
            {
                plus[j]++;
                minus[j + 1]++;
                ans++;
            }
            else if (a[i][j] == '0' && t[j] % 2)
            {
                plus[j]++;
                minus[j + 1]++;
                ans++;
            }
        }
        rep(j, 1, n + 1)
        {
            plus[j - 1] += plus[j];
            plus[j] = 0;
        }
        irep(j, n, 0)
        {
            minus[j + 1] += minus[j];
            minus[j] = 0;
        }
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