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
// ll M = 1e9 + 7;

//---------------------------------------------//
// ll gcd(ll _x, ll _y) { return _y == 0 ? _x : gcd(_y, _x % _y);}
// ll lcm(ll _x, ll _y) { return _x * _y / gcd(_x, _y); }
// ll exppow(ll _x, ll _y, ll _M = M) {
//     _x %= _M;
//     ll _r = 1;
//     while (_y > 0) {
//         if (_y % 2) {
//             _r = (_r * _x) % _M;
//         }
//         _x = (_x * _x) % _M;
//         _y /= 2;
//     }
//     return _r;
// }
// ll fracmod(ll _x, ll _y, ll _M = M) {
//     ll _z = gcd(_x, _y);
//     _x = _x / _z;
//     _y = _y / _z;
//     return (_x * exppow(_y, _M - 2, _M)) % _M;
// }

//---------------------------------------------//

const ll M = 200005;

void solve() {
    int n, m, s, t;
    cin >> n >> m;
    vvi edge;
    map<int, int> col;
    rep(i, 1, m) {
        int u, v, c;
        cin >> u >> v >> c;
        u--, v--, c--;
        edge.pb({u, v, c});
        col[c] = 0;
    }
    int ind = 0;
    for (auto &itr : col) {
        col[itr.first] = n + ind++;
    }
    vvi adj(n + ind);
    vi dp(n + ind, 1e9);
    for (auto &x : edge) {
        int u = x[0], v = x[1], c = col[x[2]];
        adj[u].pb(c);
        adj[v].pb(c);
        adj[c].pb(u);
        adj[c].pb(v);
    }
    cin >> s >> t;
    s--, t--;
    dp[s] = 0;
    priority_queue<pi> pq;
    pq.push({0, s});
    while (pq.size()) {
        int u = pq.top().second, d = -pq.top().first;
        pq.pop();
        if (dp[u] != d) {
            continue;
        }
        for (auto &v : adj[u]) {
            if (dp[v] > dp[u] + 1) {
                dp[v] = dp[u] + 1;
                pq.push({ -dp[v], v});
            }
        }
    }
    cout << dp[t] / 2;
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
