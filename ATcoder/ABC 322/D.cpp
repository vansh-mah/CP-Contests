#include <bits/stdc++.h>

#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace __gnu_pbds;
#define ordered_set tree<int, null_type,less<int>, rb_tree_tag,tree_order_statistics_node_update>

using namespace std;
#define ll long long
#define ull unsigned long long
#define INF 1e15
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
#define vvvi vector<vector<vector<int>>>
ll M = 1e9 + 7;

int n, k, p;
vvi a;
vl c;
ll dp[105][6][6][6][6][6];

ll calc(int i, int q, int r, int s, int t, int u)
{
    if (!q && !r && !s && !t && !u)
        return 0;
    if (i < 1)
        return INF;
    if (dp[i][q][r][s][t][u] != -1)
        return dp[i][q][r][s][t][u];
    ll cost = calc(i - 1, q, r, s, t, u);
    int nq = max(0, q - a[i][1]);
    int nr = max(0, r - a[i][2]);
    int ns = max(0, s - a[i][3]);
    int nt = max(0, t - a[i][4]);
    int nu = max(0, u - a[i][5]);
    cost = min(cost, c[i] + calc(i - 1, nq, nr, ns, nt, nu));
    dp[i][q][r][s][t][u] = cost;
    return cost;
}

void solve()
{
    cin >> n >> k >> p;
    a.assign(n + 5, vi(7, 0));
    c.resize(n + 5);
    rep(i, 1, n)
    {
        cin >> c[i];
        rep(j, 1, k) cin >> a[i][j];
    }
    c[n + 1] = 0;
    rep(i, k + 1, 5) a[n + 1][i] = p;
    memset(dp, -1, sizeof(dp));
    ll ans = calc(n + 1, p, p, p, p, p);
    if (ans > 1e13)
        ans = -1;
    cout << ans;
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

    int tt;
    tt = 1;
    for (int TT = 1; TT <= tt; TT++)
    {
        solve();
        cout << "\n";
    }
}
