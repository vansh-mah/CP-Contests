#include <bits/stdc++.h>

#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace __gnu_pbds;
#define ordered_set tree<int, null_type,less<int>, rb_tree_tag,tree_order_statistics_node_update>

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
ll M = 998244353;

ll binpow(ll a, ll b, ll m) {
    a %= m;
    ll res = 1;
    while (b > 0) {
        if (b & 1)
            res = res * a % m;
        a = a * a % m;
        b >>= 1;
    }
    return res;
}

void solve()
{
    vvi fct(100001);
    for (int i = 1; i <= 100000; i++)
        for (int j = i; j <= 100000; j += i)
            fct[j].pb(i);

    int n;
    cin >> n;
    vpi a(n);
    set<int> ind;
    rep(i, 0, n - 1)
    {
        cin >> a[i].first;
        a[i].second = i + 1;
        ind.insert(i + 1);
    }
    sort(a.begin(), a.end(), [&](const pi & x, const pi & y) {
        if (x.first == y.first)
            return x.second > y.second;
        return x.first > y.first;
    });
    ll ans = 0;
    rep(i, 0, n - 1)
    {
        int t = 0, ct = ind.size();
        for (auto &x : fct[a[i].second])
        {
            if (ind.find(x) != ind.end())
            {
                ind.erase(x);
                t++;
            }
        }
        ct -= t;
        ll cur = (binpow(2, ct, M) * ((binpow(2, t, M) - 1 + M) % M)) % M;
        ans = (ans + (cur * a[i].first) % M) % M;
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

    int tt = 1;
    // cin >> tt;
    for (int TT = 1; TT <= tt; TT++)
    {
        solve();
        cout << "\n";
    }
}
