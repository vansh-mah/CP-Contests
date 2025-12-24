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
    int n, m;
    cin >> m >> n;
    vpi a(n);
    vi b(m + 2, 0);
    for (auto &x : a) {
        cin >> x.first >> x.second;
        b[x.first]++;
        b[x.second + 1]--;
    }
    rep(i, 1, m) {
        b[i] += b[i - 1];
    }
    sort(a.begin(), a.end(), [&](const pi & x, const pi & y) {
        if (x.second == y.second) {
            return x.first > y.first;
        }
        return x.second > y.second;
    });
    vi dp(m + 2, 0);
    int r = 0;
    multiset<pi> pq;
    multiset<int> qp;
    irep(i, m, 1) {
        while (r < n && a[r].second >= i) {
            qp.insert(a[r].second);
            pq.insert(a[r++]);
        }
        int v = b[i] + (qp.size() ? dp[*qp.rbegin() + 1] : 0);
        dp[i] = max(dp[i + 1], v);
        while (1) {
            auto itr = pq.lower_bound({i, -1});
            if (itr != pq.end() && itr->first == i) {
                qp.erase(qp.find(itr->second));
                pq.erase(pq.find(*itr));
            }
            else {
                break;
            }
        }
    }
    cout << dp[1];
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
