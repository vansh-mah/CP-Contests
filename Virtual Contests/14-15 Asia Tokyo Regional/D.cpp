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

pi foo(int x, int y, int q) {
    if (q == 0) {
        y++;
    }
    if (q == 1) {
        y--;
    }
    if (q == 2) {
        x++;
    }
    if (q == 3) {
        x--;
    }
    return {x, y};
}

void solve() {
    int n, x, y, m;
    cin >> n >> x >> y >> m;
    vector<vector<bool>> arr(51, vector<bool>(51, 0));
    vector<vector<vector<bool>>> dp(51, vector<vector<bool>>(51, vector<bool>(4, 0)));
    dp[x][y][0] = dp[x][y][1] = dp[x][y][2] = dp[x][y][3] = 1;
    while (n--) {
        int a, b, c, d;
        cin >> a >> b >> c >> d;
        if (a > c) {
            swap(a, c);
        }
        if (b > d) {
            swap(b, d);
        }
        rep(i, a, c) {
            rep(j, b, d) {
                arr[i][j] = 1;
            }
        }
    }
    vector<set<int>> pos(4);
    pos[0].insert(1);
    pos[1].insert(0);
    pos[2].insert(3);
    pos[3].insert(2);
    while (m--) {
        int l, d;
        char ch;
        cin >> l >> ch;
        if (ch == 'N') {
            d = 0;
        }
        if (ch == 'S') {
            d = 1;
        }
        if (ch == 'E') {
            d = 2;
        }
        if (ch == 'W') {
            d = 3;
        }
        while (l--) {
            vector<vector<vector<bool>>> dp2(51, vector<vector<bool>>(51, vector<bool>(4, 0)));
            rep(i, 0, 50) {
                rep(j, 0, 50) {
                    rep(k, 0, 3) {
                        if (dp[i][j][k]) {
                            pi tp = foo(i, j, k);
                            int nx = tp.first, ny = tp.second;
                            if (nx >= 0 && nx <= 50 && ny >= 0 && ny <= 50 && arr[nx][ny]) {
                                rep(q, 0, 3) {
                                    if (pos[k].find(q) == pos[k].end()) {
                                        dp2[nx][ny][q] = 1;
                                    }
                                }
                            }
                        }
                    }
                }
            }
            swap(dp, dp2);
        }
        int ind;
        if (d == 0) {
            ind = 1;
        }
        if (d == 1) {
            ind = 0;
        }
        if (d == 2) {
            ind = 3;
        }
        if (d == 3) {
            ind = 2;
        }
        rep(i, 0, 50) {
            rep(j, 0, 50) {
                dp[i][j][ind] = 0;
            }
        }
    }
    rep(i, 0, 50) {
        rep(j, 0, 50) {
            if (dp[i][j][0] || dp[i][j][1] || dp[i][j][2] || dp[i][j][3]) {
                cout << i << " " << j << "\n";
            }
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
