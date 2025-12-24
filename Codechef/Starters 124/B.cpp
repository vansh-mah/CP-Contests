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

bool check(int l, int r) {
    int n = r - l + 1;
    vi a(n), b(n);
    rep(i, 0, n - 1) {
        a[i] = l + i;
    }
    if ((r - l + 1) % 2 && l % 2 == 0) {
        return 1;
    }
    else if ((r - l + 1) % 2 == 0) {
        int ind = 0;
        rep(i, l, r - 1) {
            b[ind] = i + 1;
            b[ind + 1] = i;
            ind += 2;
            i++;
        }
    }
    else {
        int ind = 0;
        rep(i, l, r - 3) {
            b[ind++] = i + 1;
            b[ind++] = i;
            i++;
        }
        int x[3] = {r - 2, r - 1, r};
        vi y = {r - 2, r - 1, r};
        do {
            bool f = 1;
            rep(i, 0, 2) {
                if (gcd(x[i], y[i]) > 1) {
                    f = 0;
                }
            }
            if (f) {
                break;
            }
        } while (next_permutation(y.begin(), y.end()));
        for (auto &i : y) {
            b[ind++] = i;
        }
    }
    vi c = b;
    sort(c.begin(), c.end());
    rep(i, 0, n - 1) {
        if (a[i] != c[i] || gcd(a[i], b[i]) != 1) {
            return 0;
        }
    }
    return 1;
}

void solve() {
    int l, r;
    cin >> l >> r;
    if ((r - l + 1) % 2 && l % 2 == 0) {
        cout << -1;
    }
    else if ((r - l + 1) % 2 == 0) {
        rep(i, l, r - 1) {
            cout << i + 1 << " " << i << " ";
            i++;
        }
    }
    else {
        rep(i, l, r - 3) {
            cout << i + 1 << " " << i << " ";
            i++;
        }
        int a[3] = {r - 2, r - 1, r};
        vi b = {r - 2, r - 1, r};
        do {
            bool f = 1;
            rep(i, 0, 2) {
                if (gcd(a[i], b[i]) > 1) {
                    f = 0;
                }
            }
            if (f) {
                break;
            }
        } while (next_permutation(b.begin(), b.end()));
        for (auto &x : b) {
            cout << x << " ";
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

    // rep(i, 1, 100) {
    //     rep(j, i + 1, 500) {
    //         if (!check(i, j)) {
    //             cout << i << " " << j << "\n";
    //         }
    //     }
    // }
    // return 0;

    int tt = 1;
    cin >> tt;
    for (int TT = 1; TT <= tt; TT++) {
        solve();
        cout << "\n";
    }
}
