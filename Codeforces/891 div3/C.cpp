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
    int m = n * (n - 1) / 2;
    vector<int> a(m);
    rep(i, 0, m) cin >> a[i];
    map<int, int> count;
    rep(i, 0, m) count[a[i]]++;
    vector<int> ans(n);
    ans[n - 1] = 1000000000;
    int i = 0;
    auto itr = count.begin();
    while (i < n - 1 && itr != count.end())
    {
        itr->second -= n - 1 - i;
        ans[i++] = itr->first;
        if (!itr->second)
            itr++;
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