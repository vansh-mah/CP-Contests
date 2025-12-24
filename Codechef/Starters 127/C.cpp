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

void solve() {
    int n, m;
    cin >> n >> m;
    vector<vector<pair<int, double>>> adj(n);
    rep(i, 1, m) {
        int u, v, p, q;
        cin >> u >> v >> p >> q;
        adj[u - 1].pb({v - 1, 1.0 * p / q});
    }
    auto getTopo = [&]() {
        vi ret, d(n, 0);
        rep(i, 0, n - 1) {
            for (auto &v : adj[i]) {
                d[v.first]++;
            }
        }
        queue<int> q;
        q.push(0);
        while (q.size()) {
            int u = q.front();
            q.pop();
            ret.pb(u);
            for (auto &v : adj[u]) {
                d[v.first]--;
                if (!d[v.first]) {
                    q.push(v.first);
                }
            }
        }
        return ret;
    };
    vi ord = getTopo();
    rep(i, 0, ord.size() - 1) {
        if (ord[i] == n - 1) {
            break;
        }
        if (i == ord.size() - 1) {
            cout << -1;
            return;
        }
    }
    vector<double> dp(n, 0);
    vi in(n, 0);
    for (auto &u : ord) {
        if (in[u]) {
            // dp[u] /= in[u];
        }
        for (auto &itr : adj[u]) {
            int v = itr.first;
            double p = itr.second;
            dp[v] += (dp[u] + 1.0 / p + 1);
            in[v]++;
        }
    }
    cout << fixed << setprecision(9) << dp[n - 1];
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
