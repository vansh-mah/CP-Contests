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

char a[51][51];

void solve(int T)
{
    int n;
    cin >> n;
    rep(i, 1, n) rep(j, 1, n) cin >> a[i][j];
    map<int, int> ans;
    set<pi> ones;
    rep(i, 1, n)
    {
        int cost = 0;
        int p = -1;
        rep(j, 1, n)
        {
            if (a[i][j] == 'O')
            {
                cost = INF;
                break;
            }
            if (a[i][j] == '.')
            {
                cost++;
                p = j;
            }
        }
        if (cost == 1)
            ones.insert({i, p});
        else
            ans[cost]++;
    }
    rep(j, 1, n)
    {
        int cost = 0;
        int p = -1;
        rep(i, 1, n)
        {
            if (a[i][j] == 'O')
            {
                cost = INF;
                break;
            }
            if (a[i][j] == '.')
            {
                p = i;
                cost++;
            }
        }
        if (cost == 1)
            ones.insert({p, j});
        else
            ans[cost]++;
    }
    if (ans.begin()->first == INF && !ones.size())
        cout << "Impossible";
    else if (!ones.size())
        cout << ans.begin()->first << " " << ans.begin()->second;
    else
        cout << 1 << " " << ones.size();
}

int main()
{
    cin.sync_with_stdio(false);
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    freopen("input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);

    int t;
    cin >> t;
    for (int T = 1; T <= t; T++)
    {
        cout << "Case #" << T << ": ";
        solve(T);
        cout << "\n";
    }
}
