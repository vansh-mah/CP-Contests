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

void solve()
{
    int n, m;
    cin >> n >> m;
    vector<string> a(n + 1);
    rep(i, 1, n)
    {
        cin >> a[i];
        a[i] = "/" + a[i];
    }
    vi r(n + 1, 0), c(m + 1, 0);
    rep(i, 1, n) rep(j, 1, m)
    {
        if (a[i][j] == '.')
            continue;
        r[i]++;
        c[j]++;
    }
    rep(i, 1, n)
    {
        if (r[i] % 2 == 0)
            continue;
        cout << -1;
        return;
    }
    rep(i, 1, m)
    {
        if (c[i] % 2 == 0)
            continue;
        cout << -1;
        return;
    }
    string s = "WB";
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
    }
}
