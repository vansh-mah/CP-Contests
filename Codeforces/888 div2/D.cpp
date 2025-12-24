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
    int n, i;
    cin >> n;
    vector<ll> a(n - 1);
    rep(i, 0, n - 1) cin >> a[i];
    vector<ll> arr;
    arr.push_back(a[0]);
    rep(i, 1, n - 1) arr.push_back(a[i] - a[i - 1]);
    vector<ll> extra;
    set<ll> missing;
    rep(i, 1, n + 1) missing.insert(i);
    rep(i, 0, arr.size())
    {
        // cout << arr[i] << " ";
        if (missing.find(arr[i]) == missing.end())
            extra.push_back(arr[i]);
        else
            missing.erase(arr[i]);
    }
    if (extra.size() == 0 && missing.size() == 1)
        cout << "YES";
    else if (missing.size() != 2 || extra.size() != 1)
        cout << "NO";
    else
    {
        auto itr = missing.begin();
        ll x = *itr;
        itr++;
        ll y = *itr, z = extra[0];
        if (x + y == z)
            cout << "YES";
        else
            cout << "NO";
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