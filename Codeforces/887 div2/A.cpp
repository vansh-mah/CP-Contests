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
vector<vector<int>> fib(100001);

void solve(int T)
{
    int n, m, i, j;
    cin >> n;
    vector<int> a(n);
    rep(i, 0, n) cin >> a[i];
    int ans = 0, ind = 0;
    rep(i,0,n-1)
    {
        if(a[i]>a[i+1])
        {
            cout << ans;
            return;
        }
        if(a[i+1]-a[i]<a[ind+1]-a[ind])
            ind = i;
    }
    cout << (a[ind + 1] - a[ind] + 2) / 2;
}

int main()
{
    cin.sync_with_stdio(false);
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    fib[0] = {1, 0};
    fib[1] = {0, 1};
    rep(i, 3, 100001) fib[i] = {fib[i - 1][0] + fib[i - 2][0], fib[i - 1][1] + fib[i - 2][1]};

    int t;
    cin >> t;
    for (int T = 1; T <= t; T++)
    {
        solve(T);
        cout << "\n";
    }
}