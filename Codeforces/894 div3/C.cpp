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

#define rep(a, b, c) for (int(a) = (b); (a) <= (c); ++(a))
#define irep(a, b, c) for (int(a) = (b); (a) >= (c); --(a))
#define vpl vector<pair<long long, long long>>
#define pl pair<long long, long long>
#define vl vector<long long>
#define vpi vector<pair<int, int>>
#define pi pair<int, int>
#define vi vector<int>
#define vvi vector<vector<int>>
#define ll long long
#define INF 1e9
ll M = 1e9 + 7;

void solve()
{
    int n;
    cin >> n;
    vi a(n + 1), b(n + 2, 0);
    bool f = 1;
    rep(i, 1, n)
    {
        cin >> a[i];
        if (a[i] > n)
        {
            f = 0;
            a[i] = n;
        }
        b[1]++;
        b[a[i] + 1]--;
    }
    if (!f)
    {
        cout << "NO";
        return;
    }
    rep(i, 2, n) b[i] += b[i - 1];
    rep(i, 1, n)
    {
        if (b[i] != a[i])
        {
            cout << "NO";
            return;
        }
    }
    cout << "YES";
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