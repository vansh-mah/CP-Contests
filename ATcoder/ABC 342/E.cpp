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
    vvl edge(m, vl(6));
    vvvl adj(n);
    rep(i, 0, m - 1) {
        vl& x = edge[i];
        for (auto &y : x) {
            cin >> y;
        }
        x[4]--, x[5]--;
        adj[x[5]].pb({x[4], i});
    }
    vl dp(n, -1);
    dp[n - 1] = 2ll * INF;
    priority_queue<pl> pq;
    pq.push({2ll * INF, n - 1});
    while (pq.size()) {
        int u = pq.top().second;
        ll d = pq.top().first;
        pq.pop();
        if (dp[u] != d) {
            continue;
        }
        for (auto &x : adj[u]) {
            ll v = x[0], i = x[1];
            ll l = 0, r = edge[i][2] - 1, mid, val = -1;
            while (l <= r) {
                mid = (l + r) / 2;
                if (edge[i][0] + mid * edge[i][1] + edge[i][3] <= d) {
                    val = mid;
                    l = mid + 1;
                }
                else {
                    r = mid - 1;
                }
            }
            if (val != -1 && edge[i][0] + val * edge[i][1] > dp[v]) {
                dp[v] = edge[i][0] + val * edge[i][1];
                pq.push({dp[v], v});
            }
        }
    }
    rep(i, 0, n - 2) {
        if (dp[i] == -1) {
            cout << "Unreachable\n";
        }
        else {
            cout << dp[i] << "\n";
        }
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
    for (int TT = 1; TT <= tt; TT++) {
        solve();
        cout << "\n";
    }
}
