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

void solve()
{
    int n, x;
    cin >> n;
    map<int, int> ct;
    rep(i, 1, n)
    {
        cin >> x;
        if (x <= n)
            ct[x]++;
    }
    int mx = 0;
    rep(i, 0, n + 1)
    {
        if (ct.find(i) == ct.end())
            break;
        mx++;
    }
    if (!mx)
    {
        cout << 0;
        return;
    }
    vl dp(mx + 1, INF);
    dp[0] = 0;
    rep(i, 1, mx) rep(j, 0, i - 1)
    {
        ll cur = 1ll * i * (ct[j] - 1) + j;
        dp[i] = min(dp[i], cur + dp[j]);
    }
    cout << dp[mx];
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
    cin >> tt;
    for (int TT = 1; TT <= tt; TT++)
    {
        solve();
        cout << "\n";
    }
}
