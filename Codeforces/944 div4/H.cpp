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
    int n;
    cin >> n;
    vvi a(n, vi(3));
    rep(i, 0, 2) rep(j, 0, n - 1) cin >> a[j][i];
    vvi adj(2 * n + 1);
    rep(i, 0, n - 1) {
        int x = a[i][0], y = a[i][1], z = a[i][2];
        if (x < 0) x = -x + n;
        if (y < 0) y = -y + n;
        if (z < 0) z = -z + n;
        adj[x <= n ? x + n : x - n].pb(y);
        adj[x <= n ? x + n : x - n].pb(z);
        adj[y <= n ? y + n : y - n].pb(x);
        adj[y <= n ? y + n : y - n].pb(z);
        adj[z <= n ? z + n : z - n].pb(x);
        adj[z <= n ? z + n : z - n].pb(y);
    }
    vvi adj_rev(2 * n + 1);
    rep(i, 1, 2 * n) for (auto &v : adj[i]) adj_rev[v].pb(i);
    vb vis;
    vi order;
    set<int> comp;
    function<void(int)> dfs1 = [&](int u) {
        vis[u] = 1;
        for (auto &v : adj[u]) if (!vis[v]) dfs1(v);
        order.pb(u);
    };
    function<void(int)> dfs2 = [&](int u) {
        vis[u] = 1;
        comp.insert(u);
        for (auto &v : adj_rev[u]) if (!vis[v]) dfs2(v);
    };
    vis.assign(2 * n + 1, 0);
    rep(i, 1, 2 * n) if (!vis[i]) dfs1(i);
    vis.assign(2 * n + 1, 0);
    reverse(order.begin(), order.end());
    for (auto &u : order) {
        if (!vis[u]) {
            comp.clear();
            dfs2(u);
            for (auto &i : comp) {
                if (i <= n && comp.count(i + n)) {
                    cout << "NO";
                    return;
                }
                if (i > n && comp.count(i - n)) {
                    cout << "NO";
                    return;
                }
            }
        }
    }
    cout << "YES";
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
