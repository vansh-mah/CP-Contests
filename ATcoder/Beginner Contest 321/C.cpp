#include <bits/stdc++.h>
#pragma comment(linker, "/STACK:1073741824")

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

vl nums;
vi t;

void rec(int i)
{
    if (i == 10)
    {
        if (!t.size())
            return;
        vi a = t;
        sort(a.begin(), a.end(), greater<int>());
        ll cur = 0;
        for (auto x : a)
            cur = cur * 10 + x;
        nums.pb(cur);
        return;
    }
    rec(i + 1);
    t.pb(i);
    rec(i + 1);
    t.pop_back();
}

void solve()
{
    rec(0);
    sort(nums.begin(), nums.end());
    int k;
    cin >> k;
    cout << nums[k];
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
    tt = 1;
    for (int TT = 1; TT <= tt; TT++)
    {
        solve();
        cout << "\n";
    }
}
