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

using namespace std;

#define ll long long
#define rep(a, b, c) for (int(a) = (b); (a) < (c); ++(a))
#define irep(a, b, c) for (int(a) = (b); (a) >= (c); --(a))
#define INF 1e18

ll M = 1000000007;

void solve(int T)
{
    ll m, k, x, y;
    cin >> m >> k >> x >> y;
    y = min(y, m / k);
    m -= k * y;
    if (x >= m)
    {
        cout << 0;
        return;
    }
    else if (m < k)
    {
        cout << m - x;
        return;
    }
    ll l = 0, r = m / k, mid, ans = m - x;
    while (l <= r)
    {
        mid = l + (r - l) / 2;
        ll a = mid, b = max(0ll, m - k * mid - x);
        ans = min(ans, a + b);
        if (!b)
            r = mid - 1;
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
        solve(T);
        cout << "\n";
    }
}