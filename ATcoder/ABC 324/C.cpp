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
    int n;
    string s, t;
    cin >> n >> t;
    vi ans;
    rep(k, 1, n)
    {
        cin >> s;
        if (s.length() == t.length())
        {
            int diff = 0;
            rep(i, 0, s.length() - 1) if (s[i] != t[i]) diff++;
            if (diff < 2)
                ans.pb(k);
        }
        else if (abs((int)s.length() - (int)t.length()) == 1)
        {
            int i = 0, j = 0, f = 1;
            while (i < s.length() && j < t.length())
            {
                if (s[i] == t[j])
                {
                    i++, j++;
                    continue;
                }
                if (i != j)
                    f = 0;
                if (s.length() < t.length())
                    j++;
                else
                    i++;
            }
            if (f)
                ans.pb(k);
        }
    }
    cout << ans.size() << "\n";
    for (auto &x : ans)
        cout << x << " ";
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
