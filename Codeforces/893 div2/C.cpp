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

int gcd(int a, int b)
{
    if (!a)
        return b;
    return (b, a % b);
}

void solve(int T)
{
    int n;
    cin >> n;
    vector<bool> a(n + 1, 0);
    vector<int> ans(n + 1);
    int j = 1, i = 1;
    while (i <= n)
    {
        int k = j;
        while (j <= n && !a[j])
        {
            ans[i] = j;
            a[j] = 1;
            j *= 2;
            i++;
        }
        j = k + 1;
    }
    rep(i, 1, n + 1) cout << ans[i] << " ";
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