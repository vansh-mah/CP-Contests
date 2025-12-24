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

ll factorialNumInverse[200001], naturalNumInverse[200001], fact[200001];
void InverseofNumber()
{
    naturalNumInverse[0] = naturalNumInverse[1] = 1;
    for (int i = 2; i <= 200000; i++)
        naturalNumInverse[i] = naturalNumInverse[M % i] * (M - M / i) % M;
}
void InverseofFactorial()
{
    factorialNumInverse[0] = factorialNumInverse[1] = 1;
    for (int i = 2; i <= 200000; i++)
        factorialNumInverse[i] = (naturalNumInverse[i] * factorialNumInverse[i - 1]) % M;
}
void factorial()
{
    fact[0] = 1;
    for (int i = 1; i <= 200000; i++)
        fact[i] = (fact[i - 1] * i) % M;
}
ll Binomial(ll N, ll R)
{
    ll ans = ((fact[N] * factorialNumInverse[R]) % M * factorialNumInverse[N - R]) % M;
    return ans;
}
ll ksm(ll base, ll p)
{
    ll ret = 1;
    while (p)
    {
        if (p & 1)
            ret = (ret * base) % M;
        base = (base * base) % M;
        p = p >> 1;
    }
    return ret;
}

vvi adjlist;
int sz[200001];

void dfs(int u, int p = -1)
{
    sz[u] = 1;
    for (auto v : adjlist[u])
        if (v != p)
        {
            dfs(v, u);
            sz[u] += sz[v];
        }
    return;
}

void solve()
{
    factorial();
    InverseofNumber();
    InverseofFactorial();
    int n, k;
    cin >> n >> k;
    adjlist.resize(n + 1);
    rep(i, 1, n - 1)
    {
        int u, v;
        cin >> u >> v;
        adjlist[u].push_back(v);
        adjlist[v].push_back(u);
    }
    if (k % 2)
    {
        cout << 1;
        return;
    }
    dfs(1);
    ll a = 0;
    rep(i, 2, n) if (sz[i] >= k / 2 && n - sz[i] >= k / 2) a = (a + ((Binomial(sz[i], k / 2) * Binomial(n - sz[i], k / 2)) % M)) % M;
    cout << 1 + (a * ksm(Binomial(n, k), M - 2)) % M;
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