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
    vl a(n + 1, 0);
    rep(i, 1, n) cin >> a[i];
    ll ans = 0;
    queue<int> q;
    irep(i, n, 1)
    {
        if (i % 2)
        {
            if (a[i] >= 0)
            {
                ans += a[i];
                a[i] = 0;
                while (q.size())
                {
                    ans += a[q.front()];
                    a[q.front()] = 0;
                    q.pop();
                }
            }
        }
        else
        {
            if (a[i] > 0)
                q.push(i);
            else
            {
                a[i] = 0;
                while (q.size())
                {
                    ans += a[q.front()];
                    a[q.front()] = 0;
                    q.pop();
                }
            }
        }
    }
    vl b(n + 1);
    b[n] = max(0ll, a[n]);
    irep(i, n - 1, 1) b[i] = b[i + 1] + max(a[i], 0ll);
    ll t = 0;
    rep(i, 1, n)
    {
        if (a[i] < 0)
            t = max(t, a[i] + b[i]);
        else if (a[i] > 0)
            t = max(t, b[i] - a[i]);
    }
    cout << ans + t;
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
