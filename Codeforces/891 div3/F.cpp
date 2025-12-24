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
    map<ll, ll> arr;
    vector<ll> a(n);
    rep(i, 0, n)
    {
        cin >> a[i];
        arr[a[i]]++;
    }
    int t;
    cin >> t;
    while (t--)
    {
        ll x, y;
        cin >> x >> y;
        ll l, r, mid, val = LLONG_MAX;
        if (x < 0 && y > 0)
        {
            l = x + 1;
            r = -1;
        }
        else if (x > 0 && y > 0)
        {
            l = 1;
            r = x - 1;
        }
        else if (x > 0 && y < 0)
        {
            l = x + 1;
            r = 1000000000;
        }
        else
        {
            l = -1000000000;
            r = x - 1;
        }
        while (l <= r)
        {
            mid = l + (r - l) / 2;
            if (mid * (x - mid) == y)
            {
                val = mid;
                break;
            }
            if (abs(mid * (x - mid)) > abs(y))
            {
                if (l > 0)
                    r = mid - 1;
                else
                    l = mid + 1;
            }
            else
            {
                if (l > 0)
                    l = mid + 1;
                else
                    r = mid - 1;
            }
        }
        if (val == LLONG_MAX)
            cout << 0 << " ";
        else if (val != x - val)
            cout << arr[val] * arr[x - val] << " ";
        else
            cout << arr[val] * (arr[val] - 1) / 2 << " ";
    }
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