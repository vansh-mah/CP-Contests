#include <bits/stdc++.h>

#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace __gnu_pbds;
#define ordered_set tree<int, null_type,less<int>, rb_tree_tag,tree_order_statistics_node_update>

using namespace std;
#define ll long long
#define ld long double
#define ull unsigned long long
#define INF 1e18
#define pb push_back
#define pr pop_back
#define rep(a, b, c) for (int(a) = (b); (a) <= (c); ++(a))
#define irep(a, b, c) for (int(a) = (b); (a) >= (c); --(a))
#define all(a) (a).begin(),(a).end()
#define rall(a) (a).rbegin(),(a).rend()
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
const ll M = 1000000007;
const ld EPS = 1e-9;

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
    int n, m, tmr = 0;
    ll ans = 0;
    cin >> n >> m;
    vb vis;
    vi par(n), sz(n), tin(n, -1), low(n, -1);
    vvi adj(n);
    rep(i, 1, m) {
        int u, v;
        cin >> u >> v;
        u--, v--;
        adj[u].pb(v), adj[v].pb(u);
    }

    function<void(int, int)> dfs1 = [&](int u, int p) {
        par[u] = p, sz[u] = 1, vis[u] = 1;
        for (auto &v : adj[u]) {
            if (!vis[v]) {
                dfs1(v, u);
                sz[u] += sz[v];
            }
        }
    };
    function<void(int, int)> dfs2 = [&](int u, int p) {
        vis[u] = 1, tin[u] = low[u] = tmr++;
        bool ps = 0;
        for (auto &v : adj[u]) {
            if (v == p && !ps) {
                ps = 1;
                continue;
            }
            if (vis[v]) low[u] = min(low[u], tin[v]);
            else {
                dfs2(v, u);
                low[u] = min(low[u], low[v]);
                if (low[v] > tin[u]) {
                    if (par[u] == v) ans = max(ans, 1ll * sz[u] * (n - sz[u]));
                    else ans = max(ans, 1ll * sz[v] * (n - sz[v]));
                }
            }
        }
    };
    vis.assign(n, 0);
    dfs1(0, -1);
    vis.assign(n, 0);
    dfs2(0, -1);
    cout << 1ll * n * (n - 1) / 2 - ans;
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
