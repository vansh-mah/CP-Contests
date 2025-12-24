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
#define INF 1e18

ll M = 1000000007;

void solve(int T)
{
    int n, m, d;
    cin >> n >> m >> d;
    vector<int> a(m);
    rep(i, 0, m) cin >> a[i];
    a.push_back(n + 1);
    int sum = 0, last = 0;
    if (a[0] != 1)
    {
        sum = 1;
        last = 1;
    }
    rep(i, 0, m + 1)
    {
        sum += (a[i] - 1 - last) / d;
        sum++;
        last = a[i];
    }
    sum--;
    map<int, int> ans;
    last = 0;
    if (a[0] != 1)
        last = 1;
    rep(i, 0, m)
    {
        if (!i && a[i] == 1)
        {
            ans[sum]++;
            last = 1;
            continue;
        }
        int temp = sum - 1;
        temp -= (a[i] - 1 - last) / d;
        temp -= (a[i + 1] - 1 - a[i]) / d;
        temp += (a[i + 1] - 1 - last) / d;
        last = a[i];
        ans[temp]++;
    }
    auto itr = ans.begin();
    cout << itr->first << " " << itr->second;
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