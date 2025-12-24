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

int n;
vector<string> a;
vector<vvvi> dp;

void sim(int& i, int& j, int& u, int& v, int d) {
    if (d == 0) {
        if (i && a[i - 1][j] != '#') {
            i--;
        }
        if (u && a[u - 1][v] != '#') {
            u--;
        }
    }
    else if (d == 1) {
        if (i < n - 1 && a[i + 1][j] != '#') {
            i++;
        }
        if (u < n - 1 && a[u + 1][v] != '#') {
            u++;
        }
    }
    else if (d == 2) {
        if (j && a[i][j - 1] != '#') {
            j--;
        }
        if (v && a[u][v - 1] != '#') {
            v--;
        }
    }
    else {
        if (j < n - 1 && a[i][j + 1] != '#') {
            j++;
        }
        if (v < n - 1 && a[u][v + 1] != '#') {
            v++;
        }
    }
}

void solve() {
    cin >> n;
    a.resize(n);
    for (auto &x : a) {
        cin >> x;
    }
    int sx = -1, sy, px, py;
    rep(i, 0, n - 1) {
        rep(j, 0, n - 1) {
            if (a[i][j] == 'P') {
                if (sx == -1) {
                    sx = i, sy = j;
                }
                else {
                    px = i, py = j;
                }
            }
        }
    }
    dp.assign(n, vvvi(n, vvi(n, vi(n, 1e9))));
    dp[sx][sy][px][py] = 0;
    queue<vi> q;
    q.push({0, sx, sy, px, py});
    while (q.size()) {
        vi t = q.front();
        q.pop();
        int d = -t[0], x1 = t[1], y1 = t[2], x2 = t[3], y2 = t[4];
        rep(i, 0, 3) {
            int nx1 = x1, nx2 = x2, ny1 = y1, ny2 = y2;
            sim(nx1, ny1, nx2, ny2, i);
            if (dp[nx1][ny1][nx2][ny2] > d + 1) {
                dp[nx1][ny1][nx2][ny2] = d + 1;
                q.push({ -d - 1, nx1, ny1, nx2, ny2});
            }
        }
    }
    int ans = 1e9;
    rep(i, 0, n - 1) {
        rep(j, 0, n - 1) {
            ans = min(ans, dp[i][j][i][j]);
        }
    }
    if (ans == 1e9) {
        ans = -1;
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
