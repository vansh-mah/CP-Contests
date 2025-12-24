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

struct SegTree {
    int n;
    vi a, b, lazy;
    SegTree() {}
    SegTree(int N) {
        n = N + 1;
        a.assign(4 * n + 5, 0);
        b.assign(4 * n + 5, 0);
        lazy.assign(4 * n + 5, 0);
        build(1, 0, n - 1);
    }
    int lc(int x) { return 2 * x; }
    int rc(int x) { return 2 * x + 1; }
    void build(int x, int l, int r) {
        if (l > r) {
            return;
        }
        a[x] = 0;
        b[x] = r - l + 1;
        if (l == r) return;
        int m = (l + r) / 2;
        build(lc(x), l, m);
        build(rc(x), m + 1, r);
    }
    void pushup(int x) {
        a[x] = min(a[lc(x)], a[rc(x)]);
        b[x] = (a[x] == a[lc(x)] ? b[lc(x)] : 0) +
               (a[x] == a[rc(x)] ? b[rc(x)] : 0);
    }
    void pushdown(int x) {
        a[lc(x)] += lazy[x];
        a[rc(x)] += lazy[x];
        lazy[lc(x)] += lazy[x];
        lazy[rc(x)] += lazy[x];
        lazy[x] = 0;
    }
    void update(int x, int tl, int tr, int l, int r, int v) {
        if (tl > tr || tl > r || tr < l) {
            return;
        }
        if (lazy[x] && tl < tr) {
            pushdown(x);
        }
        if (l <= tl && tr <= r) {
            a[x] += v;
            if (tl < tr) {
                lazy[x] += v;
                pushdown(x);
            }
            return;
        }
        int m = (tl + tr) / 2;
        update(lc(x), tl, m, l, r, v);
        update(rc(x), m + 1, tr, l, r, v);
        pushup(x);
    }
    int query(int x, int tl, int tr, int l, int r) {
        if (tl > tr || tl > r || tr < l) {
            return 0;
        }
        if (lazy[x] && tl < tr) {
            pushdown(x);
        }
        if (l <= tl && tr <= r) {
            return tr - tl + 1 - (!a[x] ? b[x] : 0);
        }
        int m = (tl + tr) / 2;
        return query(lc(x), tl, m, l, r) + query(rc(x), m + 1, tr, l, r);
    }
    void update(int l, int r, int v) {
        update(1, 0, n - 1, l, r, v);
    }
    int query(int l, int r) {
        return query(1, 0, n - 1, l, r);
    }
};

void solve() {
    int n;
    cin >> n;
    map<int, vi> a;
    rep(i, 0, n - 1) {
        int x;
        cin >> x;
        if (!a[x].size()) {
            a[x].pb(-1);
        }
        a[x].pb(i);
    }
    vvi pt;
    for (auto &itr : a) {
        itr.second.pb(n);
        vi arr = itr.second;
        rep(i, 1, arr.size() - 2) {
            pt.pb({arr[i - 1] + 1, arr[i], arr[i], arr[i + 1] - 1});
        }
    }
    sort(pt.begin(), pt.end());
    priority_queue<vi, vvi, greater<vi>> pq;
    SegTree st(n);
    ll ans = 0;
    for (int i = 0, j = 0; i < n; i++) {
        while (pq.size() && pq.top()[0] < i) {
            st.update(pq.top()[1], pq.top()[2], -1);
            pq.pop();
        }
        while (j < pt.size() && pt[j][0] == i) {
            st.update(pt[j][1], pt[j][3], 1);
            pq.push({pt[j][2], pt[j][1], pt[j][3]});
            j++;
        }
        ans += st.query(0, n - 1);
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
