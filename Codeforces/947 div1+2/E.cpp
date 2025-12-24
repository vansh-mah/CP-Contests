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
    int n, q;
    cin >> n >> q;
    vi a(n);
    vvi adj(n);
    for (auto &i : a) cin >> i;
    rep(i, 1, n - 1) {
        int u, v;
        cin >> u >> v;
        u--, v--;
        adj[u].pb(v), adj[v].pb(u);
    }
    vi bc(n), par(n);
    int zp = 0, zc = 0, oc = 0, tc = 0, mc = 0;
    set<int> pok;
    function<void(int, int)> dfs = [&](int u, int p) {
        par[u] = p;
        for (auto &v : adj[u]) {
            if (v == p) continue;
            dfs(v, u);
            bc[u] += a[v];
        }
        if (a[u]) {
            if (p == -1 || !a[p]) zp++;
            zc += bc[u] == 0;
            oc += bc[u] == 1;
            tc += bc[u] == 2;
            mc += bc[u] >= 3;
            if (bc[u] == 2) pok.insert(u);
        }
    };
    dfs(0, -1);
    // cout << zp << " " << zc << " " << oc << " " << tc << " " << mc << "\n";
    while (q--) {
        int u;
        cin >> u;
        u--;
        if (a[u]) {
            if (par[u] != -1) bc[par[u]]--;
            if (par[u] != -1 && a[par[u]]) {
                if (bc[par[u]] == 0) zc++, oc--;
                if (bc[par[u]] == 1) oc++, tc--, pok.erase(par[u]);
                if (bc[par[u]] == 2) tc++, mc--, pok.insert(par[u]);
            }
            else zp--;
            zp += bc[u];
            zc -= bc[u] == 0;
            oc -= bc[u] == 1;
            tc -= bc[u] == 2;
            mc -= bc[u] >= 3;
            if (bc[u] == 2) pok.erase(u);
        }
        else {
            if (par[u] != -1) bc[par[u]]++;
            if (par[u] != -1 && a[par[u]]) {
                if (bc[par[u]] == 1) oc++, zc--;
                if (bc[par[u]] == 2) tc++, oc--, pok.insert(par[u]);
                if (bc[par[u]] == 3) mc++, tc--, pok.erase(par[u]);
            }
            else zp++;
            zp -= bc[u];
            zc += bc[u] == 0;
            oc += bc[u] == 1;
            tc += bc[u] == 2;
            mc += bc[u] >= 3;
            if (bc[u] == 2) pok.insert(u);
        }
        a[u] = 1 - a[u];
        // cout << zp << " " << zc << " " << oc << " " << tc << " " << mc << ": ";
        if (zp != 1 || mc) cout << "No\n";
        else if (tc == 0 && zc == 1) cout << "Yes\n";
        else if (tc == 1 &&
                 (par[*pok.begin()] == -1 || !a[par[*pok.begin()]])) cout << "Yes\n";
        else cout << "No\n";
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
    for (int TT = 1; TT <= tt; TT++) { solve(); cout << " \n"[TT != tt]; }
}
