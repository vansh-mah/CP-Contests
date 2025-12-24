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
vector<ll> fib;
vector<vector<ll>> coeff;

void solve(int T)
{
    ll n, k;
    cin >> n >> k;
    if(k > 30)
    {
        cout<<0;
        return;
    }
    ll ans = 0;
    rep(i, 0, n + 1)
    {
        ll x = n - i * coeff[k][1];
        if(x>=0&&x%coeff[k][0]==0)
            ans++;
    }
    cout << ans;
}

int main()
{
    cin.sync_with_stdio(false);
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    fib.push_back(0);
    fib.push_back(1);
    coeff.push_back({1, 0});
    coeff.push_back({0, 1});
    int S = 2;
    while(S <= 30)
    {
        fib.push_back(fib[S - 1] + fib[S - 2]);
        coeff.push_back({coeff[S - 1][0] + coeff[S - 2][0], coeff[S - 1][1] + coeff[S - 2][1]});
        S++;
    }

    int t;
    cin >> t;
    for (int T = 1; T <= t; T++)
    {
        solve(T);
        cout << "\n";
    }
}