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

void solve()
{
    int n, m, k, t, p;
    cin >> n >> m >> k;
    multiset<int> x, y;
    ll sa = 0, sb = 0;
    rep(i, 1, n)
    {
        cin >> t;
        sa += t;
        x.insert(t);
    }
    rep(i, 1, m)
    {
        cin >> t;
        sb += t;
        y.insert(t);
    }
    map<pl, int> ind;
    map<int, pl> w;
    ind[ {sa, sb}] = 0;
    w[0] = {sa, sb};
    rep(i, 1, k)
    {
        if (i % 2)
        {
            t = *x.begin();
            p = *y.rbegin();
            if (t < p)
            {
                sa -= t;
                sb -= p;
                x.erase(x.find(t));
                y.erase(y.find(p));
                sa += p;
                sb += t;
                x.insert(p);
                y.insert(t);
            }
        }
        else
        {
            t = *y.begin();
            p = *x.rbegin();
            if (t < p)
            {
                sb -= t;
                sa -= p;
                y.erase(y.find(t));
                x.erase(x.find(p));
                sb += p;
                sa += t;
                y.insert(p);
                x.insert(t);
            }
        }
        if (ind.find({sa, sb}) != ind.end())
        {
            int x = i - ind[ {sa, sb}], rem = k - i;
            rem %= x + 1;
            if (rem == i)
                rem = 0;
            sa = w[ ind[ {sa, sb}] + rem].first;
            break;
        }
        else
        {
            ind[ {sa, sb}] = i;
            w[i] = {sa, sb};
        }
    }
    cout << sa;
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
