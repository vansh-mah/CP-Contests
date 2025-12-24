struct BIT {
    int n;
    vi bit;
    BIT(int N) {
        n = N;
        bit.assign(n, 0);
    }
    BIT(vi const &a) {
        n = a.size();
        bit.assign(n, 0);
        rep(i, 0, a.size() - 1) {
            add(i, a[i]);
        }
    }
    void add(int i, int v) {
        while (i < n) {
            bit[i] += v;
            i += i & -i;
        }
    }
    int sum(int i) {
        int ret = 0;
        while (i >= 0) {
            ret += bit[i];
            i -= i & -i;
        }
        return ret;
    }
    int sum(int l, int r) { return sum(r) - sum(l - 1); }
};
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
    vi a(n + 2, vi(m + 2, 0)), row(n + 2, vi(m + 2, 0)), col(n + 2, vi(m + 2, 0)),
    d1(n + 2, vi(m + 2, 0)), d2(n + 2, vi(m + 2, 0));
    vi x(n + 2, vi(m + 2, 0)), y(n + 2, vi(m + 2, 0)),
    z(n + 2, vi(m + 2, 0)), w(n + 2, vi(m + 2, 0));
    rep(i, 1, n) {
        string s;
        cin >> s;
        rep(j, 1, m) {
            int c = s[j - 1] == '#';
            a[i][j] = c;
            row[i][j] = row[i][j - 1] + c;
            col[i][j] = col[i - 1][j] + c;
            d1[i][j] = d1[i - 1][j - 1] + c;
            d2[i][j] = d2[i - 1][j + 1] + c;
        }
    }
    x[1][1] = a[1][1];
    y[1][1] = row[1][min(m, 1 + k)];
    w[1][1] = col[min(n, 1 + k)][1];
    rep(i, 1, n) {
        rep(j, 1, k) {
            if (i - 1 + j - 1 <= k) {
                z[1][1] += a[i][j];
            }
        }
    }
    int ans = 0;
    rep(i, 1, n) {
        rep(j, 1, m) {
            if ((i != 1) || (j != 1)) {
                x[i][j] = x[i - 1][j]col[i]
                          int tlx =, tly
            }
            ans = max(ans, x[i][j]);
            ans = max(ans, y[i][j]);
            ans = max(ans, z[i][j]);
            ans = max(ans, w[i][j]);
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
    cin >> tt;
    for (int TT = 1; TT <= tt; TT++) {
        solve();
        cout << "\n";
    }
}
