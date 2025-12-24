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

const int mx = 300005;
int n, d[mx];
ll a[mx], dp[mx][2][2];
vi adj[mx];

void build() {
    cin >> n;
    rep(i, 0, n - 1) {
        cin >> a[i];
        d[i] = 1, adj[i].clear();
    }
    rep(i, 1, n - 1) {
        int u, v;
        cin >> u >> v;
        d[--u]++, d[--v]++;
        adj[u].pb(v), adj[v].pb(u);
    }
}

void dfs(int u, int p) {
    ll ss = 0;
    vl pre(d[u] + 2, INF);
    for (auto &v : adj[u]) {
        if (v != p) {
            dfs(v, u);
            ss += dp[v][0][0];
        }
    }
    rep(i, 1, d[u]) pre[i] = i * a[u] + ss;
    for (auto &v : adj[u]) {
        if (v != p && dp[v][0][1] <= d[u]) {
            pre[dp[v][0][1]] += dp[v][1][0] - dp[v][0][0];
        }
    }
    dp[u][0][0] = dp[u][1][0] = INF;
    rep(i, 1, d[u]) {
        if (pre[i] < dp[u][1][0]) dp[u][1][0] = pre[i], dp[u][1][1] = i;
        if (dp[u][1][0] < dp[u][0][0]) {
            swap(dp[u][0][0], dp[u][1][0]);
            swap(dp[u][0][1], dp[u][1][1]);
        }
    }
}

void solve() {
    build();
    if (n == 1) {
        cout << a[0];
        return;
    }
    dfs(0, 0);
    cout << dp[0][0][0];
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
