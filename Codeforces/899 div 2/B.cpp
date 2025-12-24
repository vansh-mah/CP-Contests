#include <bits/stdc++.h>

#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace __gnu_pbds;
#define ordered_set tree<int, null_type,less<int>, rb_tree_tag,tree_order_statistics_node_update>

using namespace std;
#define ll long long
#define ull unsigned long long
#define INF 2e9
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
    int n;
    cin >> n;
    vvi a(n);
    vvi pos(51);
    rep(i, 0, n - 1)
    {
        int k;
        cin >> k;
        a[i].resize(k);
        rep(j, 0, k - 1)
        {
            cin >> a[i][j];
            pos[a[i][j]].pb(i);
        }
    }
    set<int> t;
    for (auto x : a)
        for (auto y : x)
            t.insert(y);
    int mm = t.size();
    int ans = 0;
    rep(i, 1, 50)
    {
        if (!pos[i].size())
            continue;
        set<int> p;
        rep(j, 0, n - 1)
        {
            bool f = 0;
            for (auto itr : pos[i])
                if (itr == j)
                    f = 1;
            if (f)
                continue;
            for (auto x : a[j])
                p.insert(x);
        }
        ans = max(ans, (int)p.size());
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
