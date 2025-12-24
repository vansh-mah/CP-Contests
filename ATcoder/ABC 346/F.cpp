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
    ll n;
    string s, t;
    cin >> n >> s >> t;
    int u = s.size();
    vvi a(u + 1, vi(26, 0));
    rep(i, 0, u - 1) {
        rep(j, 0, 25) {
            a[i + 1][j] = a[i][j] + (s[i] == ('a' + j));
        }
    }
    auto foo = [&](ll v) {
        ll ind = 1, pos = 1;
        for (auto &i : t) {
            if (ind > n) {
                return false;
            }
            int f = i - 'a';
            ll req = v;
            if (a[u][f] - a[pos - 1][f] < req) {
                req -= a[u][f] - a[pos - 1][f];
                ll l = ind + 1, r = n, mid, val = -1;
                while (l <= r) {
                    mid = l + (r - l) / 2;
                    if ((mid - ind) * a[u][f] >= req) {
                        val = mid;
                        r = mid - 1;
                    }
                    else {
                        l = mid + 1;
                    }
                }
                if (val == -1) {
                    return false;
                }
                req -= (val - ind - 1) * a[u][f];
                pos = 1, ind = val;
            }
            ll l = pos, r = u, mid, val = -1;
            while (l <= r) {
                mid = l + (r - l) / 2;
                if (a[mid][f] - a[pos - 1][f] >= req) {
                    val = mid;
                    r = mid - 1;
                }
                else {
                    l = mid + 1;
                }
            }
            if (val == -1) {
                return false;
            }
            pos = val + 1;
            if (pos == u + 1) {
                pos = 1, ind++;
            }
        }
        return true;
    };
    ll l = 0, r = (n * u) / t.size(), mid, ans = 0;
    while (l <= r) {
        mid = l + (r - l) / 2;
        if (foo(mid)) {
            ans = mid;
            l = mid + 1;
        }
        else {
            r = mid - 1;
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
