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
ll M = 998244353;

//---------------------------------------------//
ll gcd(ll X, ll Y) { return !Y ? X : gcd(Y, X % Y);}
ll lcm(ll X, ll Y) { return X * Y / gcd(X, Y); }
ll exppow(ll X, ll Y) { ll R = 1; X %= M; while (Y > 0) { if (Y % 2) { R = (R * X) % M; } X = (X * X) % M, Y /= 2; } return R; }
ll fracmod(ll X, ll Y) { ll Z = gcd(X, Y); X /= Z; Y /= Z; return (X * exppow(Y, M - 2)) % M; }

//---------------------------------------------//

int h[100005], p[100005], r[100005], sz[100005];
vi adj[100005];

void solve() {
    int n, q;
    cin >> n >> q;
    ll k = 0;
    rep(i, 1, n) { h[i] = 0, p[i] = i, r[i] = i, sz[i] = 1; }
    function<void(int, int, int, int)> dfs = [&](int u, int par, int root, int height) {
        p[u] = root, h[u] = height, r[u] = par;
        for (auto &v : adj[u]) {
            if (v != par) { dfs(v, u, root, height + 1); }
        }
    };
    function<void(int, int)> merge = [&](int u, int v) {
        if (sz[p[u]] > sz[p[v]]) { swap(u, v); }
        sz[p[v]] += sz[p[u]];
        dfs(u, v, p[v], h[v] + 1);
        adj[u].pb(v), adj[v].pb(u);
    };
    function<int(int, int)> find = [&](int u, int v) {
        if (p[u] != p[v]) { return 0; }
        if (h[u] > h[v]) { swap(u, v); }
        if (h[u] == h[v] && r[u] == r[v]) { return r[u]; }
        else if (h[v] == h[u] + 2 && r[r[v]] == u) { return r[v]; }
        return 0;
    };
    while (q--) {
        ll a, b, c;
        cin >> a >> b >> c;
        a = 1 + (((a * (1 + k)) % M) % 2);
        b = 1 + (((b * (1 + k)) % M) % n);
        c = 1 + (((c * (1 + k)) % M) % n);
        if (a == 1) { merge(b, c); }
        else { cout << (k = find(b, c)) << "\n"; }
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
    // cin >> tt;
    for (int TT = 1; TT <= tt; TT++) { solve(); cout << " \n"[TT != tt]; }
}
