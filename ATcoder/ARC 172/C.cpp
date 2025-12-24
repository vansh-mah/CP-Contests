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
    int n;
    string s;
    cin >> n >> s;
    vl h1(n + 1, 0), h2(n + 1, 0);
    ll p1 = 1, m1 = 1000000223, p2 = 1, m2 = 1000000409, v = 0;
    rep(i, 1, n) {
        p1 = (p1 * 59) % m1;
        p2 = (p2 * 97) % m2;
        if (s[i - 1] == 'A') {
            v++;
        }
        else {
            v--;
        }
        int val = 1181;
        if (v > 0) {
            val += 'A';
        }
        else if (v < 0) {
            val += 'B';
        }
        else {
            val += 'C';
        }
        h1[i] = (h1[i - 1] + (val * p1) % m1) % m1;
        h2[i] = (h2[i - 1] + (val * p2) % m2) % m2;
    }
    set<pl> x;
    x.insert({h1[n], h2[n]});
    p1 = p2 = 1, v = 0;
    ll cur1 = 0, cur2 = 0;
    rep(i, 2, n) {
        p1 = (p1 * 59) % m1;
        p2 = (p2 * 97) % m2;
        if (s[i - 1] == 'A') {
            v++;
        }
        else {
            v--;
        }
        int val = 1181;
        if (v > 0) {
            val += 'A';
        }
        else if (v < 0) {
            val += 'B';
        }
        else {
            val += 'C';
        }
        cur1 = (cur1 + (val * p1) % m1) % m1;
        cur2 = (cur2 + (val * p2) % m2) % m2;
        x.insert({(cur1 + h1[n] - h1[i - 1] + m1) % m1,
                  (cur2 + h2[n] - h2[i - 1] + m2) % m2
                 });
    }
    cout << x.size();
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
