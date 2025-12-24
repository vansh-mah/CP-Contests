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
ll M = 1e9 + 7;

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
    int n;
    vector<string> s(2);
    cin >> n >> s[0] >> s[1];
    vector<vector<vpi>> adj(2, vector<vpi>(n));
    rep(i, 0, 1) {
        rep(j, 0, n - 1) {
            int ni, nj;
            if (!i) {
                ni = i + 1, nj = j;
                if (s[ni][nj] == '>') {
                    nj++;
                }
                else {
                    nj--;
                }
                adj[i][j].pb({ni, nj});
            }
            if (i) {
                ni = i - 1, nj = j;
                if (s[ni][nj] == '>') {
                    nj++;
                }
                else {
                    nj--;
                }
                adj[i][j].pb({ni, nj});
            }
            ni = i, nj = j;
            if (j) {
                ni = i, nj = j - 1;
                if (s[ni][nj] == '>') {
                    nj++;
                }
                else {
                    nj--;
                }
                adj[i][j].pb({ni, nj});
            }
            if (j < n - 1) {
                ni = i, nj = j + 1;
                if (s[ni][nj] == '>') {
                    nj++;
                }
                else {
                    nj--;
                }
                adj[i][j].pb({ni, nj});
            }
        }
    }
    vvi vis(2, vi(n, 0));
    vis[0][0] = 1;
    queue<pi> q;
    q.push({0, 0});
    while (q.size()) {
        int i = q.front().first, j = q.front().second;
        q.pop();
        for (auto &itr : adj[i][j]) {
            int x = itr.first, y = itr.second;
            if (!vis[x][y]) {
                vis[x][y] = 1;
                q.push({x, y});
            }
        }
    }
    if (vis[1][n - 1]) {
        cout << "YES";
    }
    else {
        cout << "NO";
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
