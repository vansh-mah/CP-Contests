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
    int n, m;
    string s;
    cin >> n >> m >> s;
    vector<vector<int>> a(m, vector<int>(2));
    rep(i, 0, m) cin >> a[i][0] >> a[i][1];
    vector<int> firstone(n + 2, -1), firstzero(n + 2, -1);
    irep(i, n - 1, 0)
    {
        if (s[i] == '1')
            firstone[i + 1] = i + 1;
        else
            firstone[i + 1] = firstone[i + 2];
    }
    rep(i, 0, n)
    {
        if (s[i] == '0')
            firstzero[i + 1] = i + 1;
        else
            firstzero[i + 1] = firstzero[i];
    }
    set<vector<int>> ans;
    rep(i, 0, m)
    {
        int x = firstone[a[i][0]], y = firstzero[a[i][1]];
        if (x == -1 || y == -1 || x > y)
            a[i] = {-1, -1};
        else
            a[i] = {x, y};
        ans.insert(a[i]);
    }
    cout << ans.size();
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