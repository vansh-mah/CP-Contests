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

ll GCD(ll x, ll y) {return (!y ? x : GCD(y, y % x));}

void solve()
{
    int n, m;
    cin >> n >> m;
    vvi ans(n, vi(m));
    for (int i = 0, j = 0; i < min(n, m - 1); i++, j++)
    {
        int k = j;
        for (int c = 0; c < m; c++, k++)
            ans[i][c] = k % m;
    }
    for (int i = min(n, m - 1); i < n; i++)
        for (int j = 0; j < m; j++)
            ans[i][j] = j;
    vi mex(m), t(n);
    rep(i, 0, m - 1)
    {
        rep(j, 0, n - 1) t[j] = ans[j][i];
        sort(t.begin(), t.end());
        int x = 0;
        rep(j, 0, n - 1) if (t[j] == x) x++;
        mex[i] = x;
    }
    sort(mex.begin(), mex.end());
    int x = 0;
    rep(i, 0, m - 1) if (mex[i] == x) x++;
    cout << x << "\n";
    rep(i, 0, n - 1)
    {
        rep(j, 0, m - 1) cout << ans[i][j] << " ";
        cout << "\n";
    }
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
    }
}
