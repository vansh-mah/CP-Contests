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
    vector<int> a(n);
    rep(i, 0, n) cin >> a[i];
    int ans = 0;
    rep(i, 0, n)
    {
        if (!a[i] && ((i < n - 1 && !a[i + 1]) || (i == n - 1)))
        {
            ans++;
            continue;
        }
        int j = i, oc = 0, tc = 0;
        if (a[i] == 1)
            oc++;
        else if (a[i] == 2)
            tc++;
        while (i < n - 1 && a[i + 1])
        {
            i++;
            if (a[i] == 1)
                oc++;
            else if (a[i] == 2)
                tc++;
        }
        if (i < n - 1 && !a[i + 1])
            i++;
        // cout << i << " " << j << "\n";
        ans++;
        if (!a[i] && !a[j] && !tc)
            i--;
    }
    cout << ans;
}

int main()
{
    cin.sync_with_stdio(false);
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int t;
    t = 1;
    for (int T = 1; T <= t; T++)
    {
        solve(T);
        cout << "\n";
    }
}