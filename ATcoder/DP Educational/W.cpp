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

struct SegTree {
    int n;
    vl st, lazy;
    SegTree() {}
    SegTree(int N) {
        n = N;
        st.assign(4 * n + 5, 0);
        lazy.assign(4 * n + 5, 0);
    }
    int lc(int x) { return 2 * x; }
    int rc(int x) { return 2 * x + 1; }
    void pushup(int x) { st[x] = max(st[lc(x)], st[rc(x)]); }
    void pushdown(int x) {
        st[lc(x)] += lazy[x];
        st[rc(x)] += lazy[x];
        lazy[lc(x)] += lazy[x];
        lazy[rc(x)] += lazy[x];
        lazy[x] = 0;
    }
    void update(int x, int tl, int tr, int l, int r, ll v) {
        if (tl > tr || tl > r || tr < l) {
            return;
        }
        if (tl < tr && lazy[x]) {
            pushdown(x);
        }
        if (tl >= l && tr <= r) {
            st[x] += v;
            if (tl < tr) {
                lazy[x] = v;
                pushdown(x);
            }
        }
        else {
            int m = (tl + tr) / 2;
            update(lc(x), tl, m, l, r, v);
            update(rc(x), m + 1, tr, l, r, v);
            pushup(x);
        }
    }
    ll query(int x, int tl, int tr, int l, int r) {
        if (tl > tr || tl > r || tr < l) {
            return -INF;
        }
        if (tl < tr && lazy[x]) {
            pushdown(x);
        }
        if (l <= tl && tr <= r) {
            return st[x];
        }
        int m = (tl + tr) / 2;
        return max(query(lc(x), tl, m, l, r), query(rc(x), m + 1, tr, l, r));
    }
    void upd(int l, int r, ll v) { update(1, 0, n - 1, l, r, v); }
    ll query(int l, int r) { return query(1, 0, n - 1, l, r); }
};


void solve() {
    int n, m;
    cin >> n >> m;
    vvl a(m, vl(3));
    vl pref(n + 2, 0);
    rep(i, 0, m - 1) {
        cin >> a[i][0] >> a[i][1] >> a[i][2];
        pref[a[i][0]] += a[i][2];
        pref[a[i][1] + 1] -= a[i][2];
    }
    sort(a.begin(), a.end());
    SegTree st(n + 1);
    ll ans = 0;
    priority_queue<pl, vpl, greater<pl>> pq;
    for (int i = 1, j = 0; i <= n; i++) {
        pref[i] += pref[i - 1];
        while (pq.size() && pq.top().first + 1 == i) {
            st.upd(a[pq.top().second][0], a[pq.top().second][1], a[pq.top().second][2]);
            pq.pop();
        }
        ll v = pref[i] + st.query(0, i - 1);
        ans = max(ans, v);
        st.upd(i, i, v);
        while (j < m && a[j][0] == i) {
            st.upd(a[j][0], a[j][1], -a[j][2]);
            pq.push({a[j][1], j});
            j++;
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
