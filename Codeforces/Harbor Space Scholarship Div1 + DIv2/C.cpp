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
    int x;
    cin >> x;
    int y = 0, t = 1;
    vi ans;
    rep(i, 0, 30)
    {
        int j = 1 << i;
        if (j <= x)
            y = j;
    }
    while (t <= y)
    {
        ans.push_back(t);
        t *= 2;
    }
    x -= y;
    int l = y;
    irep(i, 30, 0)
    {
        if ((1 << i) & x)
        {
            y += 1 << i;
            ans.push_back(y);
        }
    }
    cout << ans.size() << "\n";
    irep(i, ans.size() - 1, 0) cout << ans[i] << " ";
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