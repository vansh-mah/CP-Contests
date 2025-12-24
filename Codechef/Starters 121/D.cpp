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

mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());

int rr() {
    return (uniform_int_distribution<int>(0, 10000000)(rng)) % 2;
}

struct DisjSet {
    int n;
    vi p, r;
    DisjSet() {};
    DisjSet(int N) {
        n = N;
        p.resize(n);
        r.resize(n);
        rep(i, 0, n - 1) {
            p[i] = i;
            r[i] = 0;
        }
    }
    int find(int u) {
        if (p[u] != u) {
            p[u] = find(p[u]);
        }
        return p[u];
    }
    bool merge(int u, int v) {
        int x = find(u), y = find(v);
        if (x == y) {
            return 0;
        }
        if (r[x] > r[y]) {
            p[y] = x;
        }
        else if (r[y] > r[x]) {
            p[x] = y;
        }
        else {
            p[x] = y;
            r[y]++;
        }
        return 1;
    }
};

void solve() {
    int n, m;
    cin >> n >> m;
    vpi a(m);
    map<pi, int> arr;
    rep(i, 0, m - 1) {
        cin >> a[i].first >> a[i].second;
        arr[a[i]] = i;
    }
    DisjSet dsu(m);
    rep(ind, 0, m - 1) {
        rep(i, -1, 1) {
            rep(j, -1, 1) {
                pi y = {a[ind].first + i, a[ind].second + j};
                if (arr.find(y) != arr.end()) {
                    dsu.merge(ind, arr[y]);
                }
            }
        }
    }
    map<int, vb> pos;
    rep(i, 0, m - 1) {
        int p = dsu.find(i);
        if (pos.find(p) == pos.end()) {
            pos[p] = {0, 0, 0, 0};
        }
        if (a[i].first == 1) {
            pos[p][0] = 1;
        }
        if (a[i].first == n) {
            pos[p][1] = 1;
        }
        if (a[i].second == 1) {
            pos[p][2] = 1;
        }
        if (a[i].second == n) {
            pos[p][3] = 1;
        }
    }
    for (auto &i : pos) {
        vb x = i.second;
        if ((x[0] && x[1]) || (x[0] && x[2]) || (x[2] && x[3]) || (x[1] && x[3])) {
            cout << "NO";
            return;
        }
    }
    cout << "YES";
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
