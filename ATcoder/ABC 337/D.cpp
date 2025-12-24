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
    int n, m, k;
    cin >> n >> m >> k;
    vector<string> s(n);
    vvi a(n + 1, vi(m + 1, 0)), b(n + 1, vi(m + 1, 0));
    vvi pa(n + 1, vi(m + 1, 0)), pb(n + 1, vi(m + 1, 0));
    for (auto &x : s) {
        cin >> x;
    }
    int ans = 1e9;
    rep(i, 0, n - 1) {
        rep(j, 0, m - 1) {
            pa[i + 1][j + 1] = pa[i + 1][j];
            pb[i + 1][j + 1] = pb[i][j + 1];
            if (s[i][j] == '.') {
                pa[i + 1][j + 1]++;
                pb[i + 1][j + 1]++;
            }
            if (s[i][j] != 'x') {
                a[i + 1][j + 1] = a[i + 1][j] + 1;
                b[i + 1][j + 1] = b[i][j + 1] + 1;
            }
            if (a[i + 1][j + 1] >= k) {
                ans = min(ans, pa[i + 1][j + 1] - pa[i + 1][j + 1 - k]);
            }
            if (b[i + 1][j + 1] >= k) {
                ans = min(ans, pb[i + 1][j + 1] - pb[i + 1 - k][j + 1]);
            }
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
