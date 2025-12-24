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
    vi a(n + 1);
    rep(i, 1, n) cin >> a[i];
    int q;
    cin >> q;
    vvi queri(q);
    vi aaa(q);
    rep(i, 0, q - 1)
    {
        cin >> queri[i][0] >> queri[i][1];
        queri[i][2] = i;
    }
    sort(queri.begin(), queri.end(), [&](const vi & x, const vi & y) {return x[0] > y[0];});
    int i = n;
    rep(j, 0, q - 1)
    {
        int l = queri[j][0], k = queri[j][1];
        while (i > l)
        {
            i--;
            a[i] = a[i] & a[i + 1];
        }
        int lo = l, hi = n, mid, ans = -1;
        while (lo <= hi)
        {
            mid = (lo + hi) / 2;
            if (a[mid] >= k)
            {
                ans = mid;
                lo = mid + 1;
            }
            else
                hi = mid - 1;
        }
        aaa[queri[j][2]] = ans;
    }
    for (auto x : aaa)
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

    int tt;
    cin >> tt;
    for (int TT = 1; TT <= tt; TT++)
    {
        solve();
        cout << "\n";
    }
}
