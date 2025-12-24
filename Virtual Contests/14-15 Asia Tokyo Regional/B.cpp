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
            r[i] = 0;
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
        }
        else if (r[y] > r[x]) {
            p[x] = y;
        }
        else {
            p[x] = y;
            r[y]++;
        }
        return 1;
    }
};

vvi adj, a;
vi taken;
vb vis, mark;

void dfs(int u, int p) {
    mark[u] = 1;
    for (auto &v : adj[u]) {
        if (v != p) {
            dfs(v, u);
        }
    }
}

void solve() {
    int n, m;
    cin >> n >> m;
    a.resize(m, vi(3));
    adj.resize(n);
    rep(i, 0, m - 1) {
        cin >> a[i][0] >> a[i][1] >> a[i][2];
        a[i][0]--, a[i][1]--;
    }
    sort(a.begin(), a.end(), [&](const vi & x, const vi & y) {
        return x[2] < y[2];
    });
    DisjSet dsu(n);
    vis.resize(m, 0);
    rep(i, 0, m - 1) {
        if (dsu.find(a[i][0]) != dsu.find(a[i][1])) {
            adj[a[i][0]].pb(a[i][1]);
            adj[a[i][1]].pb(a[i][0]);
            dsu.merge(a[i][0], a[i][1]);
            vis[i] = 1;
            taken.pb(i);
        }
    }
    int cost = 0, ans = 0;
    for (auto &i : taken) {
        mark.assign(n, 0);
        dfs(a[i][0], a[i][1]);
        bool ff = 1;
        rep(j, 0, m - 1) {
            if (!vis[j] && a[j][2] == a[i][2] &&
                    mark[a[j][0]] != mark[a[j][1]]) {
                ff = 0;
                break;
            }
        }
        if (ff) {
            ans++;
            cost += a[i][2];
        }
    }
    cout << ans << " " << cost;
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
    for (int TT = 1; TT <= tt; TT++) {
        solve();
        cout << "\n";
    }
}
