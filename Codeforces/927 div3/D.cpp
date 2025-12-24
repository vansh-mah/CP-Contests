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
    char t;
    cin >> n >> t;
    map<char, vector<string>> b;
    rep(i, 0, 2 * n - 1) {
        string x;
        cin >> x;
        b[x[1]].pb(x);
    }
    vector<pair<string, string>> ans;
    vector<string> rem;
    for (auto &itr : b) {
        sort(itr.second.begin(), itr.second.end());
        if (itr.first != t) {
            for (int i = 0; i < itr.second.size() - 1; i += 2) {
                ans.pb({itr.second[i], itr.second[i + 1]});
            }
            if (itr.second.size() % 2) {
                rem.pb(itr.second.back());
            }
        }
    }
    while (b.find(t) != b.end() && rem.size()) {
        ans.pb({rem.back(), b[t].back()});
        rem.pr();
        b[t].pr();
        if (!b[t].size()) {
            b.erase(t);
        }
    }
    if (rem.size()) {
        cout << "IMPOSSIBLE";
        return;
    }
    if (b.find(t) == b.end() || (b.find(t) != b.end() && b[t].size() % 2 == 0)) {
        for (int i = 0; i < b[t].size(); i += 2) {
            ans.pb({b[t][i], b[t][i + 1]});
        }
    }
    else {
        cout << "IMPOSSIBLE";
        return;
    }
    for (auto &x : ans) {
        cout << x.first << " " << x.second << "\n";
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
