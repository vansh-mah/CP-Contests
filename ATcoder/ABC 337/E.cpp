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
    int n;
    cin >> n;
    int x = 0, ss = 0;
    vpi arr;
    while (x < n) {
        int i = 0;
        while (x + 2 * (i + 1) - 1 <= n) {
            i++;
        }
        ss += i;
        arr.pb({x + 1, i});
        x += 2 * i - 1;
    }
    cout << ss << "\n";
    cout.flush();
    for (auto &i : arr) {
        rep(j, 0, i.second - 1) {
            cout << i.second << " ";
            rep(k, 0, i.second - 1) {
                cout << i.first + j + k << " ";
            }
            cout << "\n";
            cout.flush();
        }
    }
    string s;
    cin >> s;
    int m = s.length(), ind;
    rep(i, 0, m - 1) {
        if (s[i] == '1') {
            ind = i + 1;
            break;
        }
    }
    ss = 0;
    rep(i, 0, arr.size() - 1) {
        ss += arr[i].second;
        if (ss >= ind) {
            ss -= arr[i].second;
            int bb = arr[i].first, itr = 1, ans = -1;
            while (itr <= arr[i].second) {
                int ct = 0;
                rep(j, ss, ss + itr - 1) {
                    if (s[j] == '1') {
                        ct++;
                    }
                }
                if (ct == itr) {
                    ans = bb;
                }
                bb++;
                itr++;
            }
            if (ans != -1) {
                cout << ans << "\n";
                cout.flush();
                return;
            }
            itr = arr[i].second - 1;
            while (itr > 0) {
                int ct = 0;
                irep(j, ss + arr[i].second - 1, ss + arr[i].second - itr) {
                    if (s[j] == '1') {
                        ct++;
                    }
                }
                if (ct == itr) {
                    cout << bb << "\n";
                    cout.flush();
                    return;
                }
                bb++;
                itr--;
            }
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
    // cin >> tt;
    for (int TT = 1; TT <= tt; TT++) {
        solve();
        cout << "\n";
    }
}
