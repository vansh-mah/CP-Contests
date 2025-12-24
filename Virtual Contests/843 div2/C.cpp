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
    ll n, x, m, a, b, ans = 0;
    cin >> n >> x;
    m = n;
    irep(i, 61, 0)
    {
        a = (1ll << i) & n;
        b = (1ll << i) & x;
        if (a && !b)
        {
            a = (1ll << (i + 1)) & n;
            b = (1ll << (i + 1)) & x;
            if (a && b)
                break;
            ans = 1ll << i;
            rep(j, 0, i)
            {
                if ((1ll << j) & n)
                {
                    n ^= (1ll << j);
                    if (j != i)
                        ans -= 1ll << j;
                }
            }
            break;
        }
    }
    if (n == x)
        cout << ans + m;
    else
        cout << -1;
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
