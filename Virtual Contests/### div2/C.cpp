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
    int n;
    cin >> n;
    vii a(n);
    rep(i, 0, n) cin >> a[i];
    if (a[n - 1] == 1)
    {
        cout << "NO";
        return;
    }
    cout << "YES\n";
    vector<int> ans(n);
    int op = n;
    rep(i, 0, n)
    {
        op--;
        if (a[i] == 0)
        {
            ans[op] = 0;
            continue;
        }
        int j = i;
        while (j < n - 1 && a[j + 1] == 1)
            j++;
        ans[op] = j - i + 1;
        while (i < j)
        {
            i++;
            op--;
            ans[op] = 0;
        }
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
        solve();
        cout << "\n";
    }
}