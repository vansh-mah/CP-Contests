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
    vector<ll> a(n);
    rep(i, 0, n) cin >> a[i];
    vector<pair<int, int>> ans;
    int pos = 0, neg = 0, maxpos = 0, maxneg = 0;
    rep(i, 0, n)
    {
        if (a[i] > 0)
        {
            if (a[i] > a[maxpos])
                maxpos = i;
            pos++;
        }
        if (a[i] < 0)
        {
            if (a[i] < a[maxneg])
                maxneg = i;
            neg++;
        }
    }
    if (!pos && !neg)
    {
        cout << 0;
        return;
    }
    if (pos <= 12 && a[maxneg] < 0 && abs(a[maxneg]) >= a[maxpos])
    {
        rep(i, 0, n) if (a[i] > 0) ans.push_back({i + 1, maxneg + 1});
        irep(i, n - 2, 0) ans.push_back({i + 1, i + 2});
    }
    else if (neg <= 12 && a[maxpos] > 0 && a[maxpos] >= abs(a[maxneg]))
    {
        rep(i, 0, n) if (a[i] < 0) ans.push_back({i + 1, maxpos + 1});
        rep(i, 1, n) ans.push_back({i + 1, i});
    }
    else if (pos > neg)
    {
        rep(i, 0, 5) ans.push_back({maxpos + 1, maxpos + 1});
        rep(i, 0, n) if (a[i] < 0) ans.push_back({i + 1, maxpos + 1});
        rep(i, 1, n) ans.push_back({i + 1, i});
    }
    else
    {
        rep(i, 0, 5) ans.push_back({maxneg + 1, maxneg + 1});
        rep(i, 0, n) if (a[i] > 0) ans.push_back({i + 1, maxneg + 1});
        irep(i, n - 2, 0) ans.push_back({i + 1, i + 2});
    }
    cout << ans.size();
    rep(i, 0, ans.size()) cout << "\n"
                               << ans[i].first << " " << ans[i].second;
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