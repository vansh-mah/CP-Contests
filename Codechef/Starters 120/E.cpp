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
    ll n, k;
    cin >> n >> k;
    if (k < n * (n - 1) / 2 || k > (n - 1) * (n - 1)) {
        cout << -1;
        return;
    }
    vi a(n);
    a[0] = 1;
    k += n - 1;
    int last = n;
    ll ss = 0;
    irep(j, n - 1, 1) {
        int l = 2, r = last, mid;
        while (l <= r) {
            mid = (l + r) / 2;
            if (1ll * j * (j + 1) / 2 - 1 + mid < k) {
                l = mid + 1;
            }
            else {
                last = mid;
                r = mid - 1;
            }
        }
        k -= last;
        a[j] = last;
        ss += last - 1;
    }
    set<int> arr;
    rep(i, 2, n) {
        arr.insert(i);
    }
    cout << 1 << " ";
    rep(i, 1, n - 1) {
        if (a[i] != a[i - 1]) {
            arr.erase(a[i]);
            cout << a[i] << " ";
        }
        else {
            cout << *arr.begin() << " ";
            arr.erase(*arr.begin());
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
