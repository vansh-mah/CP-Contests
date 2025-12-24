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
    int n, k, s, d;
    cin >> n >> k >> s >> d;
    vpl a(n);
    rep(i, 0, n - 1) cin >> a[i].first >> a[i].second;
    if (s <= k && d <= k)
    {
        cout << 0;
        return;
    }
    s--;
    d--;
    ll ans = abs(a[s].first - a[d].first) + abs(a[s].second - a[d].second);
    if (!k)
    {
        cout << ans;
        return;
    }
    vl sd(k), dd(k);
    rep(i, 0, k - 1)
    {
        sd[i] = abs(a[i].first - a[s].first) + abs(a[i].second - a[s].second);
        dd[i] = abs(a[i].first - a[d].first) + abs(a[i].second - a[d].second);
    }
    sort(sd.begin(), sd.end());
    sort(dd.begin(), dd.end());
    ans = min(ans, sd[0] + dd[0]);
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
    cin >> t;
    for (int T = 1; T <= t; T++)
    {
        solve();
        cout << "\n";
    }
}
