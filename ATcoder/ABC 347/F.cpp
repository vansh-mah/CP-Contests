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
    vvl a(n + 1, vl(n + 1)), p(n + 1, vl(n + 1));
    rep(i, 1, n) {
        rep(j, 1, n) {
            cin >> a[i][j];
            p[i][j] = p[i - 1][j] + p[i][j - 1] + a[i][j] - p[i - 1][j - 1];
        }
    }
    auto foo = [&](int x, int y) {
        return p[x][y] - p[x - m][y] - p[x][y - m] + p[x - m][y - m];
    };
    vvl tl(n + 2, vl(n + 2)), bl(n + 2, vl(n + 2));
    vvl tr(n + 2, vl(n + 2)), br(n + 2, vl(n + 2));
    rep(i, 1, n) {
        rep(j, 1, n) {
            tl[i][j] = max(tl[i - 1][j - 1], max(tl[i - 1][j], tl[i][j - 1]));
            if (i >= m && j >= m) {
                tl[i][j] = max(tl[i][j], foo(i, j));
            }
        }
    }
    irep(i, n, 1) {
        rep(j, 1, n) {
            bl[i][j] = max(bl[i + 1][j - 1], max(bl[i + 1][j], bl[i][j - 1]));
            if (i + m - 1 <= n && j >= m) {
                bl[i][j] = max(bl[i][j], foo(i + m - 1, j));
            }
        }
    }
    rep(i, 1, n) {
        irep(j, n, 1) {
            tr[i][j] = max(tr[i - 1][j + 1], max(tr[i - 1][j], tr[i][j + 1]));
            if (i >= m && j + m - 1 <= n) {
                tr[i][j] = max(tr[i][j], foo(i, j + m - 1));
            }
        }
    }
    irep(i, n, 1) {
        irep(j, n, 1) {
            br[i][j] = max(br[i + 1][j + 1], max(br[i + 1][j], br[i][j + 1]));
            if (i + m - 1 <= n && j + m - 1 <= n) {
                br[i][j] = max(br[i][j], foo(i + m - 1, j + m - 1));
            }
        }
    }
    ll ans = -1;
    rep(i, 1, n - m) {
        rep(j, 1, n - m) {
            vl arr = {tl[i][j], bl[i + 1][j], tr[i][j + 1], br[i + 1][j + 1]};
            sort(arr.begin(), arr.end());
            ans = max(ans, arr[1] + arr[2] + arr[3]);
            ans = max(ans, tl[i][j] + bl[i + 1][j] + br[1][j + 1]);
            ans = max(ans, tl[i][j] + tr[i][j + 1] + br[i + 1][1]);
            ans = max(ans, tr[i][j + 1] + br[i + 1][j + 1] + tl[n][j]);
            ans = max(ans, bl[i + 1][j] + br[i + 1][j + 1] + tl[i][n]);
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
