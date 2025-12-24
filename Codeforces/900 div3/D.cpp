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
    int n, k, q, x;
    string s;
    cin >> n >> k >> s;
    s = "#" + s;
    vi a(k), b(k);
    rep(i, 0, k - 1) cin >> a[i];
    rep(i, 0, k - 1) cin >> b[i];
    vi pref(n + 2, 0);
    cin >> q;
    while (q--)
    {
        cin >> x;
        int l = 0, r = k - 1, mid, v;
        while (l <= r)
        {
            mid = (l + r) / 2;
            if (a[mid] <= x && b[mid] >= x)
            {
                v = mid;
                break;
            }
            if (a[mid] > x)
                r = mid - 1;
            else
                l = mid + 1;
        }
        x = min(x, a[v] + b[v] - x);
        pref[x]++;
        pref[a[v] + b[v] - x + 1]--;
    }
    rep(i, 0, k - 1) rep(j, a[i], b[i])
    {
        pref[j] += pref[j - 1];
        if (pref[j] % 2 == 0)
            cout << s[j];
        else
            cout << s[a[i] + b[i] - j];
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

    int tt;
    cin >> tt;
    for (int TT = 1; TT <= tt; TT++)
    {
        solve();
        cout << "\n";
    }
}
