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
#define vvl vector<vector<long long>>
#define vpi vector<pair<int, int>>
#define pi pair<int, int>
#define vi vector<int>
#define vvi vector<vector<int>>
#define vvvi vector<vector<vector<int>>>
#define ll long long
#define INF 1e18
ll M = 998244353;

ll p[40001], fact[4001], factorialNumInverse[4001], naturalNumInverse[4001];
void InverseofNumber()
{
    naturalNumInverse[0] = naturalNumInverse[1] = 1;
    for (int i = 2; i <= 4000; i++)
        naturalNumInverse[i] = naturalNumInverse[M % i] * (M - M / i) % M;
}
void InverseofFactorial()
{
    factorialNumInverse[0] = factorialNumInverse[1] = 1;
    for (int i = 2; i <= 4000; i++)
        factorialNumInverse[i] = (naturalNumInverse[i] * factorialNumInverse[i - 1]) % M;
}
void factorial()
{
    fact[0] = 1;
    for (int i = 1; i <= 4000; i++)
        fact[i] = (fact[i - 1] * i) % M;
}
ll Binomial(ll N, ll R)
{
    ll ans = ((fact[N] * factorialNumInverse[R]) % M * factorialNumInverse[N - R]) % M;
    return ans;
}

void solve()
{
    InverseofNumber();
    InverseofFactorial();
    factorial();
    ll n, k, ans = 0;
    cin >> n >> k;
    p[0] = 1;
    rep(i, 1, n) p[i] = (p[i - 1] * k) % M;
    rep(i, k, n)
    {
        ll x = (fact[k] * p[i - k]) % M;
        int j = i - k, t = 1;
        while (j >= 1 && t < k)
        {
            ll y = (Binomial(k, t) * p[j - 1]) % M;
            y = (y * fact[k - t]) % M;
            y = (y * fact[t]) % M;
            x = (x - y) % M;
            if (x < 0)
                x += M;
            t++;
            j--;
        }
        ans = (ans + x) % M;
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
        solve();
        cout << "\n";
    }
}
