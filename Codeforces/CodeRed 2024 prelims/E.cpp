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

void solve() {
    int n, l;
    cin >> n;
    l = ceil(log2(n));
    vi tin(n), tout(n), pre(n, 0), suf(n, 0);
    vvi adj(n), lift(n, vi(l + 1));
    rep(i, 1, n - 1) {
        int u, v;
        cin >> u >> v;
        u--, v--;
        adj[u].pb(v), adj[v].pb(u);
    }
    if (n == 1) {
        cout << 1;
        return;
    }
    int idx = 0;
    function<void(int, int)> dfs = [&](int u, int p) {
        tin[u] = idx++;
        lift[u][0] = p;
        rep(i, 1, l) { lift[u][i] = lift[lift[u][i - 1]][i - 1]; }
        for (auto &v : adj[u]) {
            if (v != p) { dfs(v, u); }
        }
        tout[u] = idx++;
    };
    dfs(0, 0);
    auto is_anc = [&](int u, int v) {
        return tin[u] <= tin[v] && tout[v] <= tout[u];
    };
    auto lca = [&](int u, int v) {
        if (is_anc(u, v)) { return u; }
        if (is_anc(v, u)) { return v; }
        irep(i, l, 0) {
            if (!is_anc(lift[u][i], v)) { u = lift[u][i]; }
        }
        return lift[u][0];
    };
    rep(i, 0, n - 2) {
        int p = lca(i, i + 1);
        suf[p]--;
        if (i != p && i + 1 != p) { pre[p]--; }
        if (i != p) { pre[i]++; }
        if (i + 1 != p) { pre[i + 1]++; }
    }
    vi ans(n);
    function<void(int, int)> dfs2 = [&](int u , int p) {
        for (auto &v : adj[u]) {
            if (v != p) {
                dfs2(v, u);
                pre[u] += pre[v] + suf[v];
            }
        }
        ans[u] = pre[u] - (u > 0 && u < n - 1);
    };
    dfs2(0, 0);
    for (auto &i : ans) { cout << i << " "; }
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
    for (int TT = 1; TT <= tt; TT++) { solve(); cout << " \n"[TT != tt]; }
}
