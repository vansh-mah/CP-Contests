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
    int n, h, w;
    cin >> n >> h >> w;
    vpi a(n);
    for (auto &i : a) {
        cin >> i.first >> i.second;
    }
    vvi mat(h, vi(w, 0));
    vi dp(1 << n, -1);
    function<bool(int)> dfs = [&](int mask) -> bool {
        int l = -1, r = -1;
        rep(i, 0, h - 1) {
            rep(j, 0, w - 1) {
                if (!mat[i][j]) {
                    l = i, r = j;
                    break;
                }
            }
            if (l != -1) {
                break;
            }
        }
        if (l == -1 && r == -1) {
            return 1;
        }
        rep(i, 0, n - 1) {
            if (!(mask & (1 << i))) {
                if (l + a[i].first <= h && r + a[i].second <= w) {
                    bool f = 1;
                    rep(j, l, l + a[i].first - 1) {
                        rep(k, r, r + a[i].second - 1) {
                            if (mat[j][k]) {
                                f = 0;
                            }
                        }
                    }
                    if (f) {
                        rep(j, l, l + a[i].first - 1) {
                            rep(k, r, r + a[i].second - 1) {
                                mat[j][k] = 1;
                            }
                        }
                        if (dfs(mask ^ (1 << i))) {
                            return 1;
                        }
                        rep(j, l, l + a[i].first - 1) {
                            rep(k, r, r + a[i].second - 1) {
                                mat[j][k] = 0;
                            }
                        }
                    }
                }
                if (l + a[i].second <= h && r + a[i].first <= w) {
                    bool f = 1;
                    rep(j, l, l + a[i].second - 1) {
                        rep(k, r, r + a[i].first - 1) {
                            if (mat[j][k]) {
                                f = 0;
                            }
                        }
                    }
                    if (f) {
                        rep(j, l, l + a[i].second - 1) {
                            rep(k, r, r + a[i].first - 1) {
                                mat[j][k] = 1;
                            }
                        }
                        if (dfs(mask ^ (1 << i))) {
                            return 1;
                        }
                        rep(j, l, l + a[i].second - 1) {
                            rep(k, r, r + a[i].first - 1) {
                                mat[j][k] = 0;
                            }
                        }
                    }
                }
            }
        }
        return 0;
    };
    if (dfs(0)) {
        cout << "Yes";
    }
    else {
        cout << "No";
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
