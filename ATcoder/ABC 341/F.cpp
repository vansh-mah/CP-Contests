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

int n, m;
vl a, w;
vvi adj;

void solve() {
    cin >> n >> m;
    a.resize(n);
    w.resize(n);
    adj.resize(n);
    rep(i, 1, m) {
        int u, v;
        cin >> u >> v;
        u--, v--;
        adj[u].pb(v);
        adj[v].pb(u);
    }
    for (auto &x : w) {
        cin >> x;
    }
    for (auto &x : a) {
        cin >> x;
    }
    vi ind(n);
    rep(i, 0, n - 1) {
        ind[i] = i;
    }
    sort(ind.begin(), ind.end(), [&](const int& x, const int& y) {
        return w[x] < w[y];
    });
    vl dp(n, 1);
    rep(q, 0, n - 1) {
        int i = ind[q];
        vpi b;
        for (auto &v : adj[i]) {
            b.pb({dp[v], w[v]});
        }
        m = b.size();
        vvl dp2(m + 1, vl(w[i], 0));
        rep(j, 1, m) {
            rep(k, 1, w[i] - 1) {
                dp2[j][k] = max(dp2[j - 1][k], dp2[j][k - 1]);
                if (k - b[j - 1].second >= 0) {
                    dp2[j][k] = max(dp2[j][k], b[j - 1].first + dp2[j - 1][k - b[j - 1].second]);
                }
            }
        }
        dp[i] = 1 + dp2[m][w[i] - 1];
    }
    ll ans = 0;
    rep(i, 0, n - 1) {
        ans += dp[i] * a[i];
    }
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
    // cin >> tt;
    for (int TT = 1; TT <= tt; TT++) {
        solve();
        cout << "\n";
    }
}
