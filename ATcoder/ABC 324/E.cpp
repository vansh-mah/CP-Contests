#include <bits/stdc++.h>

#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace __gnu_pbds;
#define ordered_set tree<int, null_type,less<int>, rb_tree_tag,tree_order_statistics_node_update>

using namespace std;
#define ll long long
#define ull unsigned long long
#define INF 1e18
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

void solve()
{
    string t, s;
    int n, p, q;
    cin >> n >> t;
    p = t.length();
    vi l(n), a(p + 2, 0);
    rep(i, 0, n - 1)
    {
        cin >> s;
        q = s.length();
        int j = 0, k = 0;
        while (j < p && k < q)
        {
            if (t[j] == s[k])
                j++, k++;
            else
                k++;
        }
        l[i] = j;
        j = p - 1, k = q - 1;
        while (j >= 0 && k >= 0)
        {
            if (t[j] == s[k])
                j--, k--;
            else
                k--;
        }
        a[p - j - 1]++;
    }
    irep(i, p - 1, 0) a[i] += a[i + 1];
    ll ans = 0;
    rep(i, 0, n - 1) ans += a[p - l[i]];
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
