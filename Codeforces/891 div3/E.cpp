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

ll M = 1000000007;

void solve(int T)
{
    int n;
    cin >> n;
    vector<pair<ll, int>> a(n);
    rep(i, 0, n)
    {
        a[i].second = i;
        cin >> a[i].first;
    }
    sort(a.begin(), a.end());
    vector<ll> ans(n);
    ll l = 0, r = 0;
    rep(i, 1, n) l += a[i].first - a[0].first + 1;
    rep(i, 0, n)
    {
        ans[a[i].second] += l + r + 1;
        if (i < n - 1)
        {
            l += (a[i + 1].first - a[i].first) * (i + 1);
            r -= (a[i + 1].first - a[i].first) * (n - i - 1);
        }
    }
    rep(i, 0, n) cout << ans[i] << " ";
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