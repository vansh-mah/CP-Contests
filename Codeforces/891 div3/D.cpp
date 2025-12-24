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
    int n, u, v;
    cin >> n;
    vector<pair<int, int>> a(n);
    rep(i, 0, n) cin >> a[i].first;
    rep(i, 0, n)
    {
        a[i].second = i + 1;
        cin >> u;
        a[i].first -= u;
    }
    sort(a.begin(), a.end());
    int i = n - 1;
    while (i > 0 && a[i - 1].first == a[i].first)
        i--;
    cout << n - i << "\n";
    while (i < n)
        cout << a[i++].second << " ";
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