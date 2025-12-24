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

int d[26][26];

void pt(ll x, int T)
{
    cout << "Case #" << T << ": " << x;
    return;
}

void solve(int T)
{
    string s, p;
    cin >> s;
    int n = s.length(), k;
    cin >> k;
    rep(i, 0, 25) rep(j, 0, 25)
    {
        if (i == j)
            d[i][i] = 0;
        else
            d[i][j] = INF;
    }
    rep(i, 1, k)
    {
        cin >> p;
        d[p[0] - 'A'][p[1] - 'A'] = 1;
    }
    rep(k, 0, 25) rep(i, 0, 25) rep(j, 0, 25) d[i][j] = min(d[i][j], d[i][k] + d[k][j]);
    ll ans = INF;
    rep(i, 0, 25)
    {
        ll cost = 0;
        rep(j, 0, n - 1) cost += d[s[j] - 'A'][i];
        ans = min(ans, cost);
    }
    if (ans == INF)
        ans = -1;
    pt(ans, T);
}

int main()
{
    cin.sync_with_stdio(false);
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    freopen("inputA2.txt", "r", stdin);
    freopen("outputA2.txt", "w", stdout);

    int t;
    cin >> t;
    for (int T = 1; T <= t; T++)
    {
        solve(T);
        cout << "\n";
    }
}
