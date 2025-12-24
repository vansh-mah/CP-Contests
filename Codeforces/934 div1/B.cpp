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
    int n, q;
    string s;
    cin >> n >> q >> s;
    vi a, nxt(n + 1, n);
    vl pref(n + 2, 0), suf(n + 2, 0);
    ll m = 1000002161;
    rep(i, 0, n - 3) {
        if (s[i] != s[i + 2]) {
            a.pb(i);
        }
    }
    irep(i, n - 2, 0) {
        if (s[i] != s[i + 1]) {
            nxt[i] = i + 1;
        }
        else {
            nxt[i] = nxt[i + 1];
        }
    }
    vl pp(n + 2, 1);
    rep(i, 1, n) {
        pp[i] = (pp[i - 1] * 59) % m;
        pref[i] = (pref[i - 1] + ((s[i - 1] - 'a' + 39) * pp[i]) % m) % m;
    }
    irep(i, n, 1) {
        suf[i] = (suf[i + 1] + ((s[i - 1] - 'a' + 39) * pp[n - i + 1]) % m) % m;
    }
    auto ispal = [&](int i, int j) -> bool {
        if (i == j) {
            return 1;
        }
        int len = (j - i + 1) / 2;
        int l1 = i + len, l2 = j - len + 2;
        ll left = (pref[l1] - pref[i] + m) % m, right = (suf[l2] - suf[j + 2] + m) % m;
        if (l1 < n + 1 - l2) {
            left = (left * pp[n + 1 - l2 - l1]) % m;
        }
        else {
            right = (right * pp[l1 - n - 1 + l2]) % m;
        }
        return left == right;
    };
    while (q--) {
        int l, r;
        cin >> l >> r;
        l--, r--;
        if (l == r) {
            cout << 0;
            continue;
        }
        ll v = 1ll * (r - l + 1) * (r - l + 2) / 2 - 1 - ispal(l, r) * (r - l + 1);
        if (nxt[l] > r) {
            v = 0;
        }
        else if (r - l + 1 >= 3) {
            int d = lower_bound(a.begin(), a.end(), l) - a.begin();
            if (d == a.size() || a[d] > r - 2) {
                int s = (r - l + 2) / 2;
                v -= 1ll * s * s - 1;
                if ((r - l + 1) % 2) {
                    v += r - l + 1;
                }
            }
        }
        cout << v << "\n";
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
