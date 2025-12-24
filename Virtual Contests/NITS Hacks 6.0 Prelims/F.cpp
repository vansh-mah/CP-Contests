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

void solve() {
    int n;
    string s;
    cin >> s;
    n = s.length();
    vvi l(n, vi(26, -1)), r(n, vi(26, n + 1));
    vvi dp(n, vi(n, 0));
    rep(i, 0, n - 1) {
        int v = 0;
        rep(j, i, n - 1) {
            v = (v + s[j] - 'a') % 26;
            r[i][v] = min(r[i][v], j);
        }
        v = 0;
        irep(j, i, 0) {
            v = (v + s[j] - 'a') % 26;
            l[i][v] = max(l[i][v], j);
        }
    }
    rep(i, 0, n - 1) {
        rep(j, i, n - 1) {
            dp[i][j] = 1;
        }
    }
    cout << l[1][1] << " " << r[3][1] << "\n";
    rep(len, 2, n) {
        rep(i, 0, n - len) {
            int j = i + len - 1;
            rep(p, 0, 25) {
                if (l[i][p] != -1 && r[j][p] != n + 1) {
                    int v = (i < j - 1 ? dp[i + 1][j - 1] : 0);
                    dp[l[i][p]][r[j][p]] = max( dp[l[i][p]][r[j][p]], v + 2);
                }
            }
        }
    }
    cout << dp[0][n - 1];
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
