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
#include <bitset>
#include <random>
#include <chrono>

using namespace std;

#define rep(a, b, c) for (int(a) = (b); (a) < (c); ++(a))
#define irep(a, b, c) for (int(a) = (b); (a) >= (c); --(a))
#define vpl vector<pair<long long, long long>>
#define pll pair<long long, long long>
#define vll vector<long long>
#define vpi vector<pair<int, int>>
#define pii pair<int, int>
#define vii vector<int>
#define ll long long
#define INF 1e9

void solve()
{
    int n, k;
    cin >> n >> k;
    int x = 0, y = 0;
    string s(n, '.');
    for (int i = 1; i <= n; i++)
    {
        if ((i + k - 1) / k > x)
        {
            s[i - 1] = '1';
            x++;
        }
    }
    for (int i = 1, j = n; i <= n; i++, j--)
    {
        if (s[j - 1] == '1')
            y++;
        if ((i + k - 1) / k > y)
        {
            s[j - 1] = '1';
            y++;
        }
    }
    // cout << s << "\n";
    int ans = 0;
    rep(i, 0, n) if (s[i] == '1') ans++;
    cout << ans;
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
        solve();
        cout << "\n";
    }
}