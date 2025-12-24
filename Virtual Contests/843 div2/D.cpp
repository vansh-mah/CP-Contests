#include <iostream>
#include <cstring>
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
#define INF 1e9
ll M = 1e9 + 7;

int a[300005];
int spf[300005];

void sieve()
{
    rep(i, 0, 300004) spf[i] = i;
    for (int i = 2; i < 300005; i += 2)
        spf[i] = 2;
    for (int i = 3; i < 300005; i += 2)
    {
        if (spf[i] != i)
            continue;
        for (int j = i + i; j < 300005; j += i)
            if (spf[j] == j)
                spf[j] = i;
    }
}

void solve()
{
    int n, s, t;
    cin >> n;
    rep(i, 1, n) cin >> a[i];
    cin >> s >> t;
    map<int, set<int>> m, fact;
    rep(i, 1, n)
    {
        int x = a[i];
        while (x > 1)
        {
            int y = spf[x];
            m[y].insert(i);
            fact[i].insert(y);
            while (x % y == 0)
                x /= y;
        }
    }
    vi dist(n + 1, INF), par(n + 1, -1);
    queue<int> q;
    q.push(s);
    dist[s] = 1;
    for (auto i : fact[s])
        m[i].erase(s);
    while (q.size())
    {
        int x = q.front();
        q.pop();
        vi ch;
        for (auto i : fact[x])
        {
            for (auto j : m[i])
            {
                ch.push_back(j);
                q.push(j);
                dist[j] = dist[x] + 1;
                par[j] = x;
            }
        }
        for (auto i : ch)
            for (auto j : fact[i])
                m[j].erase(i);
    }
    if (dist[t] == INF)
    {
        cout << -1;
        return;
    }
    cout << dist[t] << "\n";
    vi ans;
    while (t != -1)
    {
        ans.push_back(t);
        t = par[t];
    }
    irep(i, ans.size() - 1, 0) cout << ans[i] << " ";
}

int main()
{
    cin.sync_with_stdio(false);
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    sieve();

    int t;
    t = 1;
    for (int T = 1; T <= t; T++)
    {
        solve();
        cout << "\n";
    }
}
