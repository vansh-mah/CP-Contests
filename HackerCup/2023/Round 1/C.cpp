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

void solve()
{
    int n, q;
    string s;
    cin >> n >> s >> q;
    s = "#" + s;
    vector<map<int, int>> adj(n + 1);
    while (q--)
    {
        int x;
        cin >> x;
        adj[x][x]++;;
    }
    rep(i, 1, n)
    {
        for (auto &itr : adj[i])
        {
            int x = itr.first;
            int ct = itr.second;
            ct %= 2;
            if (!ct)
                continue;
            if (s[i] == '1')
                s[i] = '0';
            else
                s[i] = '1';
            if (i + x <= n)
                adj[i + x][x]++;
        }
        adj[i].clear();
    }
    int ans = 0;
    rep(i, 1, n)
    {
        for (auto &itr : adj[i])
        {
            int x = itr.first;
            int ct = itr.second;
            ct %= 2;
            if (!ct)
                continue;
            if (s[i] == '1')
                s[i] = '0';
            else
                s[i] = '1';
            if (i + x <= n)
                adj[i + x][x]++;
        }
        if (s[i] == '1')
        {
            ans++;
            if (i + i <= n)
                adj[i + i][i]++;
        }
    }
    cout << ans;
}

static void main2() {

#ifndef ONLINE_JUDGE
    freopen("back_in_black_chapter_1_input.txt", "r", stdin);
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
