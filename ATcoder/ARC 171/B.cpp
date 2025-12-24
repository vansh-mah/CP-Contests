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

void poo(vi& a) {
    vi b = {1, 2, 3, 4, 5, 6, 7, 8};
    bool f = 1;
    while (f) {
        f = 0;
        rep(i, 1, 8) {
            if (b[i - 1] < a[b[i - 1] - 1]) {
                b[i - 1] = a[b[i - 1] - 1];
                f = 1;
                break;
            }
        }
    }
    vi t = {6, 6, 8, 4, 5, 6, 8, 8};
    rep(i, 0, 7) {
        if (t[i] != b[i]) {
            return;
        }
    }
    for (auto &x : a) {
        cout << x << " ";
    }
    cout << "\n-------\n";
}

void foo() {
    vi a = {1, 2, 3, 4, 5, 6, 7, 8};
    do {
        poo(a);
    } while (next_permutation(a.begin(), a.end()));
}

void solve() {
    int n;
    cin >> n;
    vi a(n);
    map<int, vi> arr;
    rep(i, 0, n - 1) {
        cin >> a[i];
        a[i]--;
        arr[a[i]].pb(i);
    }
    vb mark(n, 0);
    vi t;
    for (auto &itr : arr) {
        if (itr.second.back() != itr.first) {
            cout << 0;
            return;
        }
        mark[itr.first] = 1;
        t.pb(itr.second[0]);
    }
    sort(t.begin(), t.end());
    ll ans = 1;
    int ct = 0, r = 0;
    rep(i, 0, n - 1) {
        if (mark[i]) {
            while (r < t.size() && t[r] <= i) {
                r++;
                ct++;
            }
            ans = (ans * ct) % M;
            ct--;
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
