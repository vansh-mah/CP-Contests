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

bool check(vector<ll> &a, int n, ll x, ll k)
{
    rep(i, 0, n)
    {
        if (a[i] >= x)
            return 1;
        ll cost = 0, cur = x;
        rep(j, i, n)
        {
            if (a[j] >= cur)
                return 1;
            cost += cur - a[j];
            if (cost > k)
                break;
            cur--;
        }
    }
    return 0;
}

void solve(int T)
{
    int n;
    ll k;
    cin >> n >> k;
    vector<ll> a(n);
    rep(i, 0, n) cin >> a[i];
    ll ans = 0, l = 1, r = 10000000000000000, mid;
    while (l <= r)
    {
        mid = l + (r - l) / 2;
        if (check(a, n, mid, k))
        {
            ans = mid;
            l = mid + 1;
        }
        else
            r = mid - 1;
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