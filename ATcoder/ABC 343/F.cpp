#include <bits/stdc++.h>

#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace __gnu_pbds;
#define ordered_set tree<int, null_type,less<int>, rb_tree_tag,tree_order_statistics_node_update>

using namespace std;
#define ll long long
#define ull unsigned long long
#define INF 1e9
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

    auto isSubStr = [&](string p, string q) {
        string s = p + q;
        int n = p.size(), m = q.size();
        vector<int> z(n + m);
        int l = 0, r = 0;
        for (int i = 1; i < n + m; i++) {
            if (i < r) {
                z[i] = min(r - i, z[i - l]);
            }
            while (i + z[i] < n + m && s[z[i]] == s[i + z[i]]) {
                z[i]++;
            }
            if (i + z[i] > r) {
                l = i;
                r = i + z[i];
            }
            if (i >= n && z[i] >= n) {
                return 1;
            }
        }
        return 0;
    };

    int n;
    cin >> n;
    vector<string> a(n);
    for (auto &x : a) {
        cin >> x;
    }
    sort(a.begin(), a.end(), [&](const string & x, const string & y) {
        return x.size() > y.size();
    });
    vb vis(n, 0);
    rep(i, 0, n - 1) {
        rep(j, i + 1, n - 1) {
            if (isSubStr(a[j], a[i])) {
                vis[j] = 1;
            }
        }
    }
    vector<string> b;
    rep(i, 0, n - 1) {
        if (!vis[i]) {
            b.pb(a[i]);
        }
    }
    swap(a, b);
    b.clear();
    n = a.size();
    vvi right(n, vi(n, 0));
    rep(i, 0, n - 1) {
        rep(j, 0, n - 1) {
            if (i == j) {
                continue;
            }
            ll pp = 1, M1 = 1000001677;
            ll x = 0, y = 0;
            for (int l = a[i].size() - 1, r = 0; l >= 0 && r < a[j].size(); l--, r++) {
                x = (((a[i][l] - 'a' + 7) * pp) % M1 + x) % M1;
                y = (y * 59 + a[j][r] - 'a' + 7) % M1;
                pp = (pp * 59) % M1;
                if (x == y) {
                    right[i][j] = r + 1;
                }
            }
        }
    }
    vvi dp(1 << n, vi(n, INF));
    rep(i, 0, (1 << n) - 1) {
        if (__builtin_popcount(i) == 1) {
            rep(j, 0, n - 1) {
                if ((1 << j) & i) {
                    dp[i][j] = a[j].size();
                    break;
                }
            }
        }
        rep(j, 0, n - 1) {
            if (!((1 << j) & i)) {
                continue;
            }
            rep(v, 0, n - 1) {
                if (!((1 << v) & i)) {
                    int nmask = i | (1 << v);
                    dp[nmask][v] = min((int)dp[nmask][v],
                                       (int)(dp[i][j] + a[v].size() - right[j][v]));
                }
            }
        }
    }
    int ans = INF;
    rep(i, 0, n - 1) {
        ans = min(ans, dp[(1 << n) - 1][i]);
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
