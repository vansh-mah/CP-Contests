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
    ll a, b, c;
    cin >> a >> b >> c;
    ll ans = 0, ms = c / a, md = c / b, bun, pat, tc;

    // max single
    tc = c;
    bun = 2ll * ms;
    pat = ms;
    tc -= ms * a;
    tc /= b;
    bun += 2ll * tc;
    pat += 2ll * tc;
    if (bun <= pat)
        bun--;
    else
        bun = pat;
    ans = max(ans, bun);

    // max double
    tc = c;
    bun = pat = 2ll * md;
    tc -= md * b;
    tc /= a;
    bun += 2ll * tc;
    pat += tc;
    if (bun <= pat)
        bun--;
    else
        bun = pat;
    ans = max(ans, bun);

    // max single - 1
    if (ms)
    {
        ms--;
        tc = c;
        bun = 2ll * ms;
        pat = ms;
        tc -= ms * a;
        tc /= b;
        bun += 2ll * tc;
        pat += 2ll * tc;
        if (bun <= pat)
            bun--;
        else
            bun = pat;
        ans = max(ans, bun);
    }

    // max double - 1
    if (md)
    {
        md--;
        tc = c;
        bun = pat = 2ll * md;
        tc -= md * b;
        tc /= a;
        bun += 2ll * tc;
        pat += tc;
        if (bun <= pat)
            bun--;
        else
            bun = pat;
        ans = max(ans, bun);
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
        cout << "Case #" << TT << ": ";
        solve();
        cout << "\n";
    }
}
