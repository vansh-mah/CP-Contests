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
ll gcd(ll _x, ll _y) { return _y == 0 ? _x : gcd(_y, _x % _y);}
ll lcm(ll _x, ll _y) { return _x * _y / gcd(_x, _y); }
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

int a[200005];
vector<int> adj[200005];
map<int, int> ct[200005];
ll ans;

void dfs(int u, int p = -1) {
    ct[u].clear();
    int largest = -1;
    for (auto &v : adj[u]) {
        if (v != p) {
            dfs(v, u);
            if (largest == -1 || ct[v].size() > ct[largest].size()) {
                largest = v;
            }
        }
    }
    if (largest != -1) {
        swap(ct[u], ct[largest]);
        if (ct[u].find(a[u]) != ct[u].end()) {
            ans += ct[u][a[u]];
        }
        for (auto &v : adj[u]) {
            if (v != p && v != largest) {
                for (auto &x : ct[v]) {
                    if (x.first == a[u]) {
                        ans += x.second;
                        continue;
                    }
                    if (ct[u].find(x.first) != ct[u].end()) {
                        ans += 1ll * ct[u][x.first] * x.second;
                    }
                    ct[u][x.first] += x.second;
                }
            }
        }
    }
    ct[u][a[u]] = 1;
}

void solve() {
    int n;
    cin >> n;
    rep(i, 0, n - 1) {
        cin >> a[i];
        adj[i].clear();
    }
    rep(i, 1, n - 1) {
        int u, v;
        cin >> u >> v;
        u--, v--;
        adj[u].pb(v);
        adj[v].pb(u);
    }
    ans = 0;
    dfs(0);
    cout << ans;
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
