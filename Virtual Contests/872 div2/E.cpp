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

int a[100001], x[100001];
vvi adjlist(100001), st(100001);

void dfs1(int u, int val, int p = -1)
{
    val = val ^ a[u];
    int child = 0;
    st[u].resize(32, 0);
    for (auto v : adjlist[u])
        if (v != p)
        {
            dfs1(v, val, u);
            vi temp = st[v];
            rep(i, 0, 31) st[u][i] += temp[i];
            child++;
        }
    if (!child)
    {
        rep(i, 0, 31) if ((1 << i) & val) st[u][i] = 1;
    }
    else
    {
        rep(i, 0, 31) st[u][i] = (st[u][i] == child ? 1 : 0);
    }
    cout << u << " " << val << " " << child << " : ";
    rep(i, 0, 31) cout << st[u][i] << " ";
    cout << "\n";
    return;
}

int dfs2(int u, vector<int> bt, int p = -1)
{
    int ret = 0;
    rep(i, 0, 31)
    {
        if (st[u][i] && !bt[i])
        {
            ret = 1;
            bt[i] = 1;
        }
    }
    for (auto v : adjlist[u])
        if (v != p)
            ret += dfs2(v, bt, u);
    return ret;
}

void solve()
{
    int n;
    cin >> n;
    rep(i, 1, n) cin >> a[i];
    rep(i, 1, n - 1)
    {
        int u, v;
        cin >> u >> v;
        adjlist[u].push_back(v);
        adjlist[v].push_back(u);
    }
    dfs1(1, 0);
    vi bt(32, 0);
    cout << dfs2(1, bt);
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