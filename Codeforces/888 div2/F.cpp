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
pair<int, int> ans;
int mval, xorval;

void rec(vector<pair<int, int>> &a, int x, int k)
{
    vector<pair<int, int>> zeros, ones;
    rep(i, 0, a.size())
    {
        if (((1 << k) & a[i].first) != 0)
            ones.push_back({a[i]});
        else
            zeros.push_back({a[i]});
    }
    if (!k)
    {
        if (ones.size() == 1 && zeros.size() == 1)
        {
            int val = (ones[0].first ^ x) & (zeros[0].first ^ x);
            if (val > mval)
            {
                mval = val;
                xorval = x;
                ans = {ones[0].second, zeros[0].second};
            }
        }
        if (ones.size() > 1)
        {
            int val = (ones[0].first ^ x) & (ones[1].first ^ x);
            if (val > mval)
            {
                mval = val;
                xorval = x;
                ans = {ones[0].second, ones[1].second};
            }
        }
        x |= 1;
        if (zeros.size() > 1)
        {
            int val = (zeros[0].first ^ x) & (zeros[1].first ^ x);
            if (val > mval)
            {
                mval = val;
                xorval = x;
                ans = {zeros[0].second, zeros[1].second};
            }
        }
        return;
    }
    if (ones.size() == 1 && zeros.size() == 1)
        return rec(a, x, k - 1);
    if (ones.size() > 1)
        rec(ones, x, k - 1);
    if (zeros.size() > 1)
        rec(zeros, x | (1 << k), k - 1);
    return;
}

void solve(int T)
{
    int n, i, j, k;
    cin >> n >> k;
    vector<pair<int, int>> a(n);
    rep(i, 0, n)
    {
        cin >> j;
        a[i] = {j, i + 1};
    }
    ans = {-1, -1};
    mval = xorval = -1;
    rec(a, 0, k - 1);
    cout << ans.first << " " << ans.second << " " << xorval;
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