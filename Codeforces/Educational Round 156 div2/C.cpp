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
    ll n, pos;
    string s;
    cin >> s >> pos;
    n = s.length();
    s = "#" + s;
    ll ind = 1, cur = n;
    while (pos - cur > 0)
    {
        ind++;
        pos -= cur;
        cur--;
    }
    stack<int> a;
    for (int i = 1, j = 1; j < ind; j++)
    {
        if (!a.size())
        {
            a.push(i++);
            j--;
        }
        else if (i <= n && s[a.top()] > s[i])
        {
            s[a.top()] = '#';
            a.pop();
        }
        else if (i <= n)
        {
            a.push(i++);
            j--;
        }
        else
        {
            s[a.top()] = '#';
            a.pop();
        }
    }
    rep(i, 1, n)
    {
        if (s[i] != '#')
            pos--;
        if (!pos)
        {
            cout << s[i];
            return;
        }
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

    int tt = 1;
    cin >> tt;
    for (int TT = 1; TT <= tt; TT++)
    {
        solve();
        // cout << "\n";
    }
}
