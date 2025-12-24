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
    int n, m, x;
    cin >> n;
    vector<vector<ll>> a(n);
    rep(i, 0, n)
    {
        cin >> m;
        rep(j, 0, m)
        {
            cin >> x;
            a[i].push_back(x);
        }
        sort(a[i].begin(), a[i].end());
    }
    vector<ll> arr;
    int mi = 0;
    rep(i, 0, n)
    {
        arr.push_back(a[i][1]);
        if (a[i][0] < a[mi][0])
            mi = i;
    }
    sort(arr.begin(), arr.end());
    ll ans = a[mi][0];
    rep(i, 1, n) ans += arr[i];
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