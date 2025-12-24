#include <bits/stdc++.h>

#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace __gnu_pbds;
#define ordered_set tree<int, null_type,less<int>, rb_tree_tag,tree_order_statistics_node_update>

using namespace std;
#define ll long long
#define ull unsigned long long
#define INF 1e15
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

bool foo(ll n, ll m)
{
    int ta = 0, tb = 0;
    while (n % 2 == 0)
    {
        ta++;
        n /= 2;
    }
    while (m % 2 == 0)
    {
        tb++;
        m /= 2;
    }
    if (n % m == 0)
        return 1;
    return 0;
}

void solve()
{
    ll n, m, ans = 0;
    cin >> n >> m;
    set<ll> f;
    if (!foo(n, m))
    {
        cout << -1;
        return;
    }
    while (n)
    {
        n -= (n / m) * m;
        if (!n)
            break;
        if (f.find(n) != f.end())
        {
            ans = -1;
            break;
        }
        f.insert(n);
        ans += n;
        n *= 2ll;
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
