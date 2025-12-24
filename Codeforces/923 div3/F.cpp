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
ll M = 998244353;

//---------------------------------------------//
int gcd(int _x, int _y) { return _y == 0 ? _x : gcd(_y, _x % _y);}
int lcm(int _x, int _y) { return min(1ll * _x * _y / gcd(_x, _y), (ll)INT_MAX); }
ll exppow(ll _x, ll _y, ll _M = M) {
    _x %= _M;
    ll _r = 1;
    while (_y > 0) {
        if (_y % 2) {
            _r = (_r * _x) % _M;
        }
        _x = (_x * _x) % _M;
        _y /= 2;
    }
    return _r;
}
ll fracmod(ll _x, ll _y, ll _M = M) {
    ll _z = gcd(_x, _y);
    _x = _x / _z;
    _y = _y / _z;
    return (_x * exppow(_y, _M - 2, _M)) % _M;
}

//---------------------------------------------//

struct DisjSet {
    int n;
    vi p, r;
    DisjSet() {};
    DisjSet(int N) {
        n = N;
        p.resize(n);
        r.resize(n);
        rep(i, 0, n - 1) {
            p[i] = i;
            r[i] = 1;
        }
    }
    int find(int u) {
        if (p[u] != u) {
            p[u] = find(p[u]);
        }
        return p[u];
    }
    bool merge(int u, int v) {
        int x = find(u), y = find(v);
        if (x == y) {
            return 0;
        }
        if (r[x] > r[y]) {
            p[y] = x;
            r[x] += r[y];
        }
        else {
            p[x] = y;
            r[y] += r[x];
        }
        return 1;
    }
};


vvvi adj;
vi cyc;
vb vis;

bool dfs(int u, int t, int p) {
    vis[u] = 1;
    cyc.pb(u);
    if (u == t) {
        return 1;
    }
    for (auto &i : adj[u]) {
        int v = i[0];
        if (v != p && !vis[v] && dfs(v, t, u)) {
            return 1;
        }
    }
    cyc.pr();
    return 0;
}

void solve() {
    adj.clear();
    cyc.clear();
    int n, m;
    cin >> n >> m;
    adj.resize(n);
    vis.assign(n, 0);
    vvi edge;
    rep(i, 1, m) {
        int u, v, c;
        cin >> u >> v >> c;
        u--, v--;
        adj[u].pb({v, c});
        adj[v].pb({u, c});
        edge.pb({u, v, c});
    }
    sort(edge.begin(), edge.end(), [&](const vi & x, const vi & y) {
        return x[2] < y[2];
    });
    int x, y, cost;
    DisjSet dsu(n);
    irep(i, m - 1, 0) {
        if (dsu.find(edge[i][0]) == dsu.find(edge[i][1])) {
            x = edge[i][0], y = edge[i][1], cost = edge[i][2];
        }
        dsu.merge(edge[i][0], edge[i][1]);
    }
    dfs(x, y, y);
    cout << cost << " " << cyc.size() << "\n";
    for (auto &i : cyc) {
        cout << i + 1 << " ";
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
    for (int TT = 1; TT <= tt; TT++) {
        solve();
        cout << "\n";
    }
}
