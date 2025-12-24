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

bool comp(pair<ll, int> &a, pair<ll, int> &b)
{
    if (a.first > b.first)
        return 1;
    if (a.first < b.first)
        return 0;
    if (a.second < b.second)
        return 1;
    return 0;
}

void solve(int T)
{
    int n;
    ll k;
    cin >> n >> k;
    vector<pair<ll, int>> a(n);
    rep(i, 0, n)
    {
        cin >> a[i].first;
        a[i].first %= k;
        if(!a[i].first)
            a[i].first = k;
        a[i].second = i + 1;
    }
    sort(a.begin(), a.end(), comp);
    rep(i, 0, n) cout << a[i].second << " ";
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