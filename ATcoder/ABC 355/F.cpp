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

struct DisjSet {
    int n;
    vi p, r;
    DisjSet() {};
    DisjSet(int N) {
        n = N, p.resize(n), r.resize(n);
        rep(i, 0, n - 1) p[i] = i, r[i] = 0;
    }
    int find(int u) {
        if (p[u] != u) p[u] = find(p[u]);
        return p[u];
    }
    bool merge(int u, int v) {
        int x = find(u), y = find(v);
        if (x == y) return 0;
        if (r[x] > r[y]) p[y] = x;
        else if (r[y] > r[x]) p[x] = y;
        else p[x] = y, r[y]++;
        return 1;
    }
};

void solve() {
    int n, q;
    cin >> n >> q;
    vvi edge(n - 1, vi(3));
    for (auto &i : edge) {
        cin >> i[0] >> i[1] >> i[2];
        i[0]--, i[1]--;
    }
    sort(edge.begin(), edge.end(), [&](const vi & x, const vi & y) {
        return x[2] < y[2];
    });
    vector<DisjSet> a(11, DisjSet(n));
    int cost = 0;
    rep(i, 0, n - 2) {
        cost += a[edge[i][2]].merge(edge[i][0], edge[i][1]) * edge[i][2];
        if (i < n - 2 && edge[i][2] < edge[i + 1][2]) {
            rep(c, edge[i][2] + 1, edge[i + 1][2]) a[c] = a[c - 1];
        }
    }
    while (q--) {
        int u, v, w;
        cin >> u >> v >> w;
        u--, v--;
        int first;
        rep(c, 1, 10) {
            if (a[c].find(u) == a[c].find(v)) {
                first = c;
                break;
            }
        }
        if (first > w) {
            cost += w - first;
            rep(c, w, first - 1) a[c].merge(u, v);
        }
        cout << cost << "\n";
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
