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
#define vvvl vector<vector<vector<ll>>>
#define popcount(x) (__builtin_popcountll(x))
ll M = 1000000007;

//---------------------------------------------//
ll gcd(ll X, ll Y) { return !Y ? X : gcd(Y, X % Y);}
ll lcm(ll X, ll Y) { return X * Y / gcd(X, Y); }
ll exppow(ll X, ll Y) { ll R = 1; X %= M; while (Y > 0) { if (Y % 2) { R = (R * X) % M; } X = (X * X) % M, Y /= 2; } return R; }
ll fracmod(ll X, ll Y) { ll Z = gcd(X, Y); X /= Z; Y /= Z; return (X * exppow(Y, M - 2)) % M; }

//---------------------------------------------//

int a[200005], tin[200005], tout[200005];
vector<int> adj[200005];
map<int, int> st[800025];

void solve() {
    int n, q, tmr = 0;
    cin >> n >> q;
    rep(i, 0, n - 1) { adj[i].clear(); }
    rep(i, 0, n - 1) { cin >> a[i]; }
    rep(i, 1, n - 1) {
        int u, v;
        cin >> u >> v;
        u--, v--;
        adj[u].pb(v), adj[v].pb(u);
    }

    function<void(int, int)> dfs = [&](int u, int p) {
        tin[u] = tmr++;
        for (auto &v : adj[u]) {
            if (v != p) {
                dfs(v, u);
            }
        }
        tout[u] = tmr;
    };
    dfs(0, 0);

    rep(i, 0, 4 * n + 5) { st[i].clear(); }
    function<void(int, int, int, int, int, int)> upd = [&](int x, int tl, int tr, int i, int p, int c) {
        if (tl > tr || tl > i || i > tr) { return; }
        if (p != -1) {
            st[x][p]--;
            if (!st[x][p]) { st[x].erase(p); }
        }
        st[x][c]++;
        if (tl < tr) {
            int m = (tl + tr) / 2;
            upd(2 * x, tl, m, i, p, c);
            upd(2 * x + 1, m + 1, tr, i, p, c);
        }
    };
    function<int(int, int, int, int, int, int)> ask = [&](int x, int tl, int tr, int l, int r, int c) -> int {
        if (tl > tr || tl > r || l > tr) { return 0; }
        if (l <= tl && tr <= r) {
            return st[x][c];
        }
        int m = (tl + tr) / 2;
        return ask(2 * x, tl, m, l, r, c) + ask(2 * x + 1, m + 1, tr, l, r, c);
    };

    rep(i, 0, n - 1) { upd(1, 0, n - 1, tin[i], -1, a[i]); }

    while (q--) {
        int t, u, x;
        cin >> t >> u >> x;
        u--;
        if (t == 1) {
            upd(1, 0, n - 1, tin[u], a[u], x);
            a[u] = x;
        }
        else {
            cout << ask(1, 0, n - 1, tin[u], tout[u] - 1, x) << "\n";
        }
    }
}

int main() {
    cin.sync_with_stdio(false);
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

#ifndef ONLINE_JUDGE
    freopen("input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);
#endif

    int tt = 1;
    cin >> tt;
    for (int TT = 1; TT <= tt; TT++) { solve(); }
}
