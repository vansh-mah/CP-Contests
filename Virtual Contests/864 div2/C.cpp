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
ll M = 1e9 + 7;

int n, m, a, b, c;

int query(int x, int y, bool q)
{
    int ret = -1;
    if (q)
        cout << "? ";
    else
        cout << "! ";
    cout << x << " " << y << "\n";
    cout.flush();
    if (q)
        cin >> ret;
    return ret;
}

void solve(int p, int q)
{
    cin >> n >> m;
    int x = query(1, 1, 1), y;
    y = min(m, x + 1);
    x = min(n, x + 1);
    b = query(x, y, 1);
    if (b)
    {
        if (x - b < 1)
            y -= b;
        else if (y - b < 1)
            x -= b;
        else
        {
            c = query(x - b, y, 1);
            if (c)
                y -= b;
            else
                x -= b;
        }
    }
    query(x, y, 0);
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

    random_device dev;
    mt19937 rng(dev());
    uniform_int_distribution<mt19937::result_type> dist1(1, 10000000);
    uniform_int_distribution<mt19937::result_type> dist2(1, 10000);

    int tt = 1;
    cin >> tt;
    for (int TT = 1; TT <= tt; TT++)
    {
        int x = dist1(rng), y = dist2(rng);
        a = max(x - 1, y - 1);
        b = max(x - 1, m - y);
        c = max(n - x, m - y);
        solve(x, y);
        cout << "\n";
    }
}
