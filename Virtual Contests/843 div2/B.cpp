#include <iostream>
#include <cstring>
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
    cin >> n;
    vvi a(n + 1);
    map<int, int> b;
    rep(i, 1, n)
    {
        cin >> m;
        a[i].resize(m + 1);
        a[i][0] = m;
        rep(j, 1, m)
        {
            cin >> a[i][j];
            b[a[i][j]]++;
        }
    }
    bool f = 0;
    rep(i, 1, n)
    {
        f = 1;
        rep(j, 1, a[i][0])
        {
            if (b[a[i][j]] == 1)
            {
                f = 0;
                break;
            }
        }
        if (f)
            break;
    }
    if (f)
        cout << "Yes";
    else
        cout << "No";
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
