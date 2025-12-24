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

int px, py, ax, ay, bx, by;

bool circle(ll x1, ll y1, ll x2, ll y2, double r1, double r2)
{
    if (sqrt((x1 - x2) * (x1 - x2) + (y1 - y2) * (y1 - y2)) <= r1 + r2)
        return 1;
    return 0;
}

bool isInside(ll circle_x, ll circle_y, double r, ll x, ll y)
{
    if (sqrt((x - circle_x) * (x - circle_x) + (y - circle_y) * (y - circle_y)) <= r)
        return 1;
    else
        return 0;
}

bool ispos(double r)
{
    if (isInside(ax, ay, r, px, py) && isInside(ax, ay, r, 0, 0))
        return 1;
    if (isInside(bx, by, r, px, py) && isInside(bx, by, r, 0, 0))
        return 1;
    if (isInside(ax, ay, r, px, py) && isInside(bx, by, r, 0, 0) && circle(ax, ay, bx, by, r, r))
        return 1;
    if (isInside(ax, ay, r, 0, 0) && isInside(bx, by, r, px, py) && circle(ax, ay, bx, by, r, r))
        return 1;
    return 0;
}

void solve()
{
    cin >> px >> py >> ax >> ay >> bx >> by;
    double l = 0, r = 2000000, mid, ans = r;
    rep(i, 1, 200)
    {
        mid = (l + r) / 2.0;
        if (ispos(mid))
        {
            ans = mid;
            r = mid;
        }
        else
            l = mid;
    }
    cout << fixed << setprecision(10) << ans;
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
        cout << "\n";
    }
}
