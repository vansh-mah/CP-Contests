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
    int n, t;
    cin >> n >> t;
    vector<set<int>> adj(n), bdj;
    rep(i, 1, n - 1) {
        int u, v;
        cin >> u >> v;
        u--, v--;
        adj[u].insert(v), adj[v].insert(u);
    }
    bdj = adj;
    vi dp(n), ans(n);
    function<int(int, int)> dfs1 = [&](int u, int p) -> int {
        dp[u] = 0;
        for (auto itr = adj[u].begin(); itr != adj[u].end();) {
            int v = *itr;
            if (v != p) {
                itr++;
                adj[v].erase(u), adj[u].erase(v);
                dp[u] += !dfs1(v, u);
            }
            else itr++;
        }
        return dp[u];
    };
    dfs1(0, 0);
    swap(adj, bdj);
    function<void(int, int)> dfs2 = [&](int u, int p) {
        int x, y;
        if (u != p) {
            x = dp[u], y = dp[p];
            dp[p] -= !dp[u];
            dp[u] += !dp[p];
        }
        ans[u] = dp[u] > 0;
        for (auto &v : adj[u]) if (v != p) dfs2(v, u);
        if (u != p) dp[u] = x, dp[p] = y;
    };
    dfs2(0, 0);
    rep(i, 1, t) {
        int u;
        cin >> u;
        if (ans[u - 1]) cout << "Ron\n";
        else cout << "Hermione\n";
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
