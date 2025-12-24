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
ll M = 1000000007;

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

class node {
public:
    ll a, b, c, ab, bc, abc;
    node(): a(0), b(0), c(0), ab(0), bc(0), abc(0) {}
    node operator+(node x) {
        node ret;
        ret.a = a + x.a, ret.b = b + x.b, ret.c = c + x.c;
        ret.ab = ab + x.ab + a * x.b;
        ret.bc = bc + x.bc + b * x.c;
        ret.abc = abc + x.abc + a * x.bc + ab * x.c;
        return ret;
    }
    void operator=(const node& x) {
        a = x.a, b = x.b, c = x.c;
        ab = x.ab, bc = x.bc;
        abc = x.abc;
    }
    void foo(char v) {
        a = (v == 'a' ? 1 : 0);
        b = (v == 'b' ? 1 : 0);
        c = (v == 'c' ? 1 : 0);
        ab = bc = abc = 0;
    }
};

template <class T> class SegTree {
public:
    int n;
    vector<T> st;
    SegTree() {}
    SegTree(int N): n(N) { st.resize(4 * n + 5, node()); }
    int lc(int x) { return 2 * x; }
    int rc(int x) { return 2 * x + 1; }
    void pushup(int x) { st[x] =  st[lc(x)] + st[rc(x)]; }
    void update(int x, int tl, int tr, int i, char v) {
        if (tl > tr || tl > i || i > tr) { return; }
        if (tl == tr) {
            st[x].foo(v);
            return;
        }
        int m = (tl + tr) / 2;
        update(lc(x), tl, m, i, v);
        update(rc(x), m + 1, tr, i, v);
        pushup(x);
    }
    T query(int x, int tl, int tr, int l, int r) {
        if (tl > tr || tl > r || l > tr) { return node(); }
        if (l <= tl && tr <= r) { return st[x]; }
        int m = (tl + tr) / 2;
        return query(lc(x), tl, m, l, r) + query(rc(x), m + 1, tr, l, r);
    }
    void update(int i, char v) { update(1, 0, n - 1, i, v); }
    T query(int l, int r) { return query(1, 0, n - 1, l, r); }
};

void solve() {
    int n, q;
    string s;
    cin >> n >> q >> s;
    SegTree<node> st(n);
    ll ans = 0;
    rep(i, 0, n - 1) { st.update(i, s[i]); }
    while (q--) {
        int j;
        char ch;
        cin >> j >> ch;
        st.update(j - 1, ch);
        cout << st.query(0, n - 1).abc << "\n";
        st.update(j - 1, s[j - 1]);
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
        // cout << "\n";
    }
}
