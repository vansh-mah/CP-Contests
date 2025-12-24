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
int M = 1e9 + 7;

class DisjSet
{
public:
    int n;
    int *p, *r;
    DisjSet(int N)
    {
        n = N;
        p = new int[n];
        r = new int[n];
        rep(i, 0, n - 1)
        {
            p[i] = i;
            r[i] = 0;
        }
    }
    int find(int u)
    {
        if (p[u] == u)
            return u;
        p[u] = find(p[u]);
        return p[u];
    }
    bool merge(int x, int y)
    {
        int px = find(x), py = find(y);
        if (px == py)
            return 0;
        if (r[px] < r[py])
            p[px] = py;
        else if (r[py] < r[px])
            p[py] = px;
        else
        {
            p[px] = py;
            r[py]++;
        }
        return 1;
    }
};

vi d1, d2;
vvi adj;

void dfs1(int u, int x, int p = -1)
{
    d1[u] = x;
    for (auto v : adj[u])
        if (v != p)
            dfs1(v, x + 1, u);
}

void dfs2(int u, int x, int p = -1)
{
    d2[u] = x;
    for (auto v : adj[u])
        if (v != p)
            dfs2(v, x + 1, u);
}

void solve()
{
    int n;
    cin >> n;
    adj.resize(n);
    d1.assign(n, 0);
    d2.assign(n, 0);
    rep(i, 1, n - 1)
    {
        int u, v;
        cin >> u >> v;
        u--;
        v--;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    dfs1(0, 0);
    int x = 0, y = 0;
    rep(i, 0, n - 1) if (d1[i] > d1[x]) x = i;
    d1.assign(n, 0);
    dfs1(x, 0);
    rep(i, 0, n - 1) if (d1[i] > d1[y]) y = i;
    dfs2(y, 0, -1);
    map<int, vi> arr, brr;
    rep(i, 0, n - 1)
    {
        arr[d1[i]].push_back(i);
        brr[d2[i]].push_back(i);
    }
    DisjSet dsu(n);
    vi ans(n + 1);
    ans[n] = n;
    int sz = n;
    irep(i, n - 1, 1)
    {
        for (auto itr : arr[i])
            if (dsu.merge(x, itr))
                sz--;
        for (auto itr : brr[i])
            if (dsu.merge(y, itr))
                sz--;
        ans[i] = sz;
    }
    rep(i, 1, n) cout << ans[i] << " ";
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
