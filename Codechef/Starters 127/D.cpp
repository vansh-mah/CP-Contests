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
    ll n, k;
    cin >> n >> k;
    vl a(n);
    for (auto &i : a) {
        cin >> i;
    }
    auto foo = [&](ll h) {
        int v = 0, w = 0;
        priority_queue<ll> g, s;
        rep(i, 0, n - 1) {
            if (a[i] % k) {
                if (a[i] >= h) {
                    v++;
                }
                else if (a[i] * k >= h) {
                    w++;
                }
            }
            else {
                if (a[i] >= h) {
                    g.push(a[i]);
                }
                else {
                    s.push(a[i]);
                }
            }
        }
        while (w-- && (g.size() || s.size())) {
            v++;
            if (s.size()) {
                ll u = s.top() / k;
                s.pop();
                if (u % k == 0) {
                    s.push(u);
                }
            }
            else {
                ll u = g.top() / k;
                g.pop();
                if (u % k == 0) {
                    if (u >= h) {
                        g.push(u);
                    }
                    else {
                        s.push(u);
                    }
                }
                else {
                    v++;
                    if (u < h) {
                        v--;
                        w++;
                    }
                }
            }
        }
        v += g.size();
        return v >= h;
    };
    ll l = 0, r = n, mid, ans = 0;
    while (l <= r) {
        mid = (l + r) / 2;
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
    cin >> tt;
    for (int TT = 1; TT <= tt; TT++) {
        solve();
        if (TT < tt)
            cout << "\n";
    }
}
