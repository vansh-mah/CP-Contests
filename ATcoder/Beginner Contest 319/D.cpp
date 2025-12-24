#include <bits/stdc++.h>

using namespace std;

#define ll long long
#define INF 1e9
#define pb push_back()
#define pr pop_back()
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

bool check(vl &a, ll m, ll w)
{
    int n = a.size();
    ll s = 0;
    int i = 0;
    while (i < n)
    {
        s++;
        ll cur = 0;
        if (a[i] > w)
            return 0;
        cur += a[i];
        i++;
        while (i < n && cur + a[i] + 1 <= w)
        {
            cur += a[i] + 1;
            i++;
        }
    }
    return (s <= m);
}

void solve()
{
    int n;
    ll m;
    cin >> n >> m;
    vl a(n);
    rep(i, 0, n - 1) cin >> a[i];
    ll ans = 0, l = 1, r = 1e18, mid;
    while (l <= r)
    {
        mid = l + (r - l) / 2;
        if (check(a, m, mid))
        {
            ans = mid;
            r = mid - 1;
        }
        else
            l = mid + 1;
    }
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

    int t;
    t = 1;
    for (int T = 1; T <= t; T++)
    {
        solve();
        cout << "\n";
    }
}
