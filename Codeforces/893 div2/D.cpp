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

int dpl[3005][3005][3], dpr[3005][3005][3];

void solve(int T)
{
    int n, k;
    string s;
    cin >> n >> k >> s;
    rep(i, 0, n + 1) rep(j, 0, n + 1) rep(p, 0, 2) dpl[i][j][p] = dpr[i][j][p] = 0;
    int oc = 0;
    rep(i, 0, n) if (s[i] == '1') oc++;
    vector<vector<int>> arr;
    map<int, int> m;
    if (k >= oc)
        m[n] = 0;
    if (k >= n - oc)
        m[0] = n;
    rep(p, 0, 2)
    {
        rep(i, 0, n)
        {
            int cost = 0;
            rep(j, i, n)
            {
                if (s[j] - '0' != p)
                    cost++;
                dpl[j][cost][p] = max(dpl[j][cost][p], j - i + 1);
                dpr[i][cost][p] = max(dpr[i][cost][p], j - i + 1);
                // cout << p << " -> " << i + 1 << ", " << j + 1 << " : " << cost << "\n";
            }
        }
    }
    rep(p, 0, 2)
    {
        rep(j, 0, n)
        {
            rep(i, 0, n + 1)
            {
                if (j)
                    dpl[j][i][p] = max(dpl[j][i][p], dpl[j - 1][i][p]);
                if (i)
                    dpl[j][i][p] = max(dpl[j][i][p], dpl[j][i - 1][p]);
            }
        }
        irep(j, n - 1, 0)
        {
            rep(i, 0, n + 1)
            {
                if (j < n - 1)
                    dpr[j][i][p] = max(dpr[j][i][p], dpr[j + 1][i][p]);
                if (i)
                    dpr[j][i][p] = max(dpr[j][i][p], dpr[j][i - 1][p]);
            }
        }
    }
    rep(i, 1, n)
    {
        rep(j, 0, k + 1)
        {
            int a = dpl[i - 1][j][0], b = dpr[i][k - j][1];
            m[a] = max(m[a], b);

            a = dpr[i][k - j][0];
            b = dpl[i - 1][j][1];
            m[a] = max(m[a], b);
        }
    }
    for (auto itr = m.begin(); itr != m.end(); itr++)
        arr.push_back({itr->first, itr->second});
    // rep(j, 0, arr.size()) cout << arr[j][0] << " " << arr[j][1] << "\n";
    rep(i, 1, n + 1)
    {
        int ans = 0;
        rep(j, 0, arr.size())
            ans = max(ans, i * arr[j][0] + arr[j][1]);
        cout << ans << " ";
    }
}

/*
1
2 0
01
*/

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