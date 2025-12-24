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
int random(int l, int r) {
    mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());
    return uniform_int_distribution<int>(l, r)(rng);
}

//---------------------------------------------//

void solve() {
    int n, m;
    cin >> n >> m;
    vvvi adj(n);
    rep(i, 1, m) {
        int x, y, c;
        cin >> x >> y >> c;
        x--, y--;
        adj[y].pb({x, c}), adj[x].pb({y, -c});
    }

    vi a(n), d(n), ans(n, -1), lone;
    vb vis(n);
    vvi comp;

    function<void(int, int)> dfs = [&](int u, int c) {
        vis[u] = 1, d[u] = c;
        comp.back().pb(u);
        for (auto &v : adj[u]) if (!vis[v[0]]) dfs(v[0], c + v[1]);
    };
    rep(i, 0, n - 1) {
        if (!vis[i]) {
            comp.pb({});
            dfs(i, 0);
            if (comp.back().size() == 1) lone.pb(comp.back()[0]), comp.pr();
        }
    }
    if (lone.size() == 1) comp.pb(lone);
    m = comp.size();

    function<bool(int, int)> foo = [&](int i, int p) -> bool {
        for (auto &j : comp[i]) if (p + d[j] < 0 || p + d[j] >= n || vis[p + d[j]]) return 0;
        for (auto &j : comp[i]) a[p + d[j]] = j + 1, vis[p + d[j]] = 1;
        if (i == m - 1) return 1;
        rep(j, 0, n - 1) if (!vis[j] && foo(i + 1, j)) return 1;
        for (auto &j : comp[i]) a[p + d[j]] = -2, vis[p + d[j]] = 0;
        return 0;
    };

    rep(i, 0, m - 1) {
        swap(comp[i], comp[0]);
        int pos = 0, x;
        rep(j, 0, n - 1) {
            a.assign(n, -2);
            vis.assign(n, 0);
            if (foo(0, j)) pos++, x = j;
            if (pos > 1) break;
        }
        swap(comp[i], comp[0]);
        if (pos == 1) for (auto &j : comp[i]) ans[j] = d[j] + x + 1;
    }
    for (auto &i : ans) cout << i << " ";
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
    // cin >> tt;
    for (int TT = 1; TT <= tt; TT++) { solve(); cout << " \n"[TT != tt]; }
}
