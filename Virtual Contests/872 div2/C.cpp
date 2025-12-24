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

void solve()
{
    int n, m, x1 = 0, x2 = 0;
    cin >> n >> m;
    vi a;
    rep(i, 0, n - 1)
    {
        int x;
        cin >> x;
        if (x == -1)
            x1++;
        else if (x == -2)
            x2++;
        else
            a.push_back(x);
    }
    sort(a.begin(), a.end());
    n = distance(a.begin(), unique(a.begin(), a.end()));
    int ans = min(m, max(n + x1, n + x2));
    rep(i, 0, n - 1)
        ans = max(ans, min(a[i], i + 1 + x1) + min(m - a[i], n - i - 1 + x2));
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