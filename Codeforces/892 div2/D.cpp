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

bool comp(const vector<int> &a, const vector<int> &b)
{
    if (a[3] < b[3])
        return 1;
    if (a[3] == b[3] && a[2] < b[2])
        return 1;
    return 0;
}

bool check(const vector<int> &a, const vector<int> &b)
{
    if (a[0] >= b[0] && a[0] <= b[1])
        return 1;
    if (a[1] >= b[0] && a[1] <= b[1])
        return 1;
    return 0;
}

int bs(vector<vector<int>> &a, int x)
{
    int l = 0, r = a.size() - 1, mid;
    while (l <= r)
    {
        mid = (l + r) / 2;
        if (x < a[mid][0])
            l = mid + 1;
        else if (x > a[mid][1])
            r = mid - 1;
        else
            return a[mid][1];
    }
    return x;
}

void solve(int T)
{
    int n, m;
    cin >> n;
    vector<vector<int>> a(n, vector<int>(4));
    rep(i, 0, n) rep(j, 0, 4) cin >> a[i][j];
    sort(a.begin(), a.end(), comp);
    int sz = 1;
    vector<vector<int>> ranges;
    ranges.push_back({a[n - 1][0], a[n - 1][3]});
    irep(i, n - 2, 0)
    {
        a[i][1] = a[i][3];
        if (check(a[i], ranges[sz - 1]))
            ranges[sz - 1][0] = min(ranges[sz - 1][0], a[i][0]);
        else
        {
            ranges.push_back({a[i][0], a[i][3]});
            sz++;
        }
    }
    cin >> m;
    rep(i, 0, m)
    {
        int x;
        cin >> x;
        cout << bs(ranges, x) << " ";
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