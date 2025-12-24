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

ll a[85][85], r[85][85], d[85][85];

void solve() {
    int n;
    cin >> n;
    rep(i, 0, n - 1) {
        rep(j, 0, n - 1) {
            cin >> a[i][j];
        }
    }
    rep(i, 0, n - 1) {
        rep(j, 0, n - 2) {
            cin >> r[i][j];
        }
    }
    rep(i, 0, n - 2) {
        rep(j, 0, n - 1) {
            cin >> d[i][j];
        }
    }
    ll ans = INF;
    vector<vector<map<ll, pl>>> dp(n + 1, vector<map<ll, pl>>(n + 1));
    dp[0][0][0] = {0, 0};
    rep(i, 0, n - 1) {
        rep(j, 0, n - 1) {
            for (auto &itr : dp[i][j]) {
                if (i == n - 1 && j == n - 1) {
                    ans = min(ans, itr.second.first);
                    continue;
                }
                ll mv = max(a[i][j], itr.first);
                if (i + 1 < n) {
                    ll req = max(0ll, d[i][j] - itr.second.second);
                    ll moves = (req + mv - 1) / mv;
                    ll left = itr.second.first + moves + 1;
                    ll right = itr.second.second + mv * moves - d[i][j];
                    if (dp[i + 1][j].find(mv) == dp[i + 1][j].end()) {
                        dp[i + 1][j][mv] = {left, right};
                    }
                    else if (dp[i + 1][j][mv].first > left) {
                        dp[i + 1][j][mv] = {left, right};
                    }
                    else if (dp[i + 1][j][mv].first == left) {
                        dp[i + 1][j][mv].second = max(dp[i + 1][j][mv].second, right);
                    }
                }
                if (j + 1 < n) {
                    ll req = max(0ll, r[i][j] - itr.second.second);
                    ll moves = (req + mv - 1) / mv;
                    ll left = itr.second.first + moves + 1;
                    ll right = itr.second.second + mv * moves - r[i][j];
                    if (dp[i][j + 1].find(mv) == dp[i][j + 1].end()) {
                        dp[i][j + 1][mv] = {left, right};
                    }
                    else if (dp[i][j + 1][mv].first > left) {
                        dp[i][j + 1][mv] = {left, right};
                    }
                    else if (dp[i][j + 1][mv].first == left) {
                        dp[i][j + 1][mv].second = max(dp[i][j + 1][mv].second, right);
                    }
                }
            }
            dp[i][j].clear();
        }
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
