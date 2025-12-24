#include <bits/stdc++.h>

using namespace std;

#define ll long long
#define INF 1e9
#define pb push_back
#define pr pop_back
#define rep(a, b, c) for (int(a) = (b); (a) <= (c); ++(a))
#define irep(a, b, c) for (int(a) = (b); (a) >= (c); --(a))
#define pi pair<int, int>
#define pl pair<ll, ll>
#define vi vector<int>
#define vb vector<bool>
#define vl vector<ll>
#define vpi vector<pair<int, int>>
#define vpl vector<pair<ll, ll>>
#define vvi vector<vector<int>>
#define vvl vector<vector<ll>>
ll M = 1e9 + 7;

ll GCD(ll x, ll y) { return (y == 0 ? x : GCD(y % x, x)); }

vi a, vis;
int num;
set<int> dun;

bool dfs(int i, int k)
{
    vis[i] = num++;
    bool ret = 0;
    if (vis[a[i]] != -1)
    {
        if (dun.find(a[i]) != dun.end() || num - vis[a[i]] == k)
            ret = 1;
        else
            ret = 0;
    }
    else
        ret = dfs(a[i], k);
    if (ret)
        dun.insert(i);
    return ret;
}


void solve()
{
    int n, k;
    cin >> n >> k;
    dun.clear();
    a.assign(n + 1, 0);
    vis.assign(n + 1, -1);
    rep(i, 1, n) cin >> a[i];
    if (k == 1)
    {
        rep(i, 1, n)
        {
            if (a[i] != i)
            {
                cout << "NO";
                return;
            }
        }
        cout << "YES";
        return;
    }
    rep(i, 1, n)
    {
        if (dun.find(i) != dun.end())
            continue;
        num = 0;
        if (!dfs(i, k))
        {
            cout << "NO";
            return;
        }
    }
    cout << "YES";
}

int main()
{
    cin.sync_with_stdio(false);
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

#ifndef ONLINE_JUDGE
    freopen("input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);
#endif

    int t;
    cin >> t;
    for (int T = 1; T <= t; T++)
    {
        solve();
        cout << "\n";
    }
}
