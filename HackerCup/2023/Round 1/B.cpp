#include <bits/stdc++.h>
#include <inttypes.h>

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

vl a;
map<pl, pl> dp;

pl rec(ll x, ll s)
{
    if (x > 1 && !s)
        return { INF, INF};
    if (x == 1)
        return {s, 1};
    if (dp.find({x, s}) != dp.end())
        return dp[ {x, s}];
    ll p = INF, q = -1;
    for (auto &i : a)
    {
        if (x % i == 0 && s - i >= 0)
        {
            pl t = rec(x / i, s - i);
            if (t.first + 1 < p)
            {
                p = t.first + 1;
                q = i;
            }
        }
    }
    dp[ {x, s}] = {p, q};
    return dp[ {x, s}];
}

void solve()
{
    ll x, s = 41, t = 0;
    cin >> x;
    dp.clear();
    a.clear();
    rep(i, 2, 41) if (x % i == 0) a.pb(i);
    vl ans;
    while (1)
    {
        pl t = rec(x, s);
        if (t.first == INF)
        {
            cout << -1;
            return;
        }
        if (t.second == 1)
        {
            rep(j, 1, t.first) ans.pb(1);
            break;
        }
        ans.pb(t.second);
        x /= t.second;
        s -= t.second;
    }
    cout << ans.size() << " ";
    for (auto &x : ans)
        cout << x << " ";
}

static void main2() {

#ifndef ONLINE_JUDGE
    freopen("input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);
#endif

    int tt = 1;
    cin >> tt;
    for (int TT = 1; TT <= tt; TT++)
    {
        cout << "Case #" << TT << ": ";
        solve();
        cout << "\n";
    }
}

static void run_with_stack_size(void (*func)(), size_t stsize) {
    char *stack, *send;
    stack = (char *)malloc(stsize);
    send = stack + stsize - 16;
    send = (char *)((uintptr_t)send / 16 * 16);
    asm volatile(
        "mov %%esp, (%0)\n"
        "mov %0, %%esp\n"
        :
        : "r" (send));
    func();
    asm volatile(
        "mov (%0), %%esp\n"
        :
        : "r" (send));
    free(stack);
}

int main()
{
    cin.sync_with_stdio(false);
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    run_with_stack_size(main2, 64 * 1024 * 1024);
}
