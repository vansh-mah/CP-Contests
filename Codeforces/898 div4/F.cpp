#include <bits/stdc++.h>

using namespace std;

#define ll long long
#define ull unsigned long long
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
#define vvvi vector<vector<vector<int>>>
ll M = 1e9 + 7;

void solve()
{
    int n, k;
    cin >> n >> k;
    vi a(n + 1), h(n + 1), pos(n + 1, 0), pref(n + 1, 0);
    rep(i, 1, n) cin >> a[i];
    rep(i, 1, n) cin >> h[i];
    rep(i, 1, n) pref[i] = a[i] + pref[i - 1];
    pos[n] = n;
    irep(i, n - 1, 1)
    {
        if (h[i] % h[i + 1] == 0)
            pos[i] = pos[i + 1];
        else
            pos[i] = i;
    }
    int ans = 0;
    rep(i, 1, n)
    {
        int l = i, r = pos[i], mid;
        while (l <= r)
        {
            mid = (l + r) / 2;
            if (pref[mid] - pref[i - 1] <= k)
            {
                ans = max(ans, mid - i + 1);
                l = mid + 1;
            }
            else
                r = mid - 1;
        }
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

    int tt;
    cin >> tt;
    for (int TT = 1; TT <= tt; TT++)
    {
        solve();
        cout << "\n";
    }
}
