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

bool foo(ll r, ll c, ll xa, ll ya, ll xb, ll yb, ll d, bool ff) {
    bool ret = 1;
    int turn = 0;
    while (xa < xb) {
        if (turn % 2 == 0) {
            xa++;
            if (!ff) {
                if (ya > yb) {
                    ya--;
                }
                else if (ya < yb) {
                    ya++;
                }
            }
            else {
                ya += d;
                if (ya < 1) {
                    ya = 1;
                }
                if (ya > c) {
                    ya = c;
                }
            }
        }
        else {
            xb--;
            if (!ff) {
                yb += d;
                if (yb < 1) {
                    yb = 1;
                }
                if (yb > c) {
                    yb = c;
                }
            }
            else {
                if (yb > ya) {
                    yb--;
                }
                if (yb < ya) {
                    yb++;
                }
            }
        }
        // cout << xa << " " << xb << " : " << ya << " " << yb << "\n";
        turn++;
    }
    // cout << "----------\n";
    return (xa == xb && ya == yb);
}

void solve() {
    ll r, c, xa, xb, ya, yb;
    cin >> r >> c >> xa >> ya >> xb >> yb;
    if (xa >= xb) {
        cout << "Draw";
        return;
    }
    bool ff = 0;
    if ((xb - xa) % 2 == 0) {
        ff = 1;
    }
    bool a = foo(r, c, xa, ya, xb, yb, 1, ff), b = foo(r, c, xa, ya, xb, yb, -1, ff);
    if (!a || !b) {
        cout << "Draw";
    }
    else if (ff) {
        cout << "Bob";
    }
    else {
        cout << "Alice";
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
