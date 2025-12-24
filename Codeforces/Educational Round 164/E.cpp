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
#define popcount(x) (__builtin_popcountll(x))
ll M = 1000000007;

//---------------------------------------------//
ll gcd(ll X, ll Y) { return !Y ? X : gcd(Y, X % Y);}
ll lcm(ll X, ll Y) { return X * Y / gcd(X, Y); }
ll exppow(ll X, ll Y) { ll R = 1; X %= M; while (Y > 0) { if (Y % 2) { R = (R * X) % M; } X = (X * X) % M, Y /= 2; } return R; }
ll fracmod(ll X, ll Y) { ll Z = gcd(X, Y); X /= Z; Y /= Z; return (X * exppow(Y, M - 2)) % M; }

//---------------------------------------------//

struct SegTree {
    int n;
    vi st;
    vb left, right;
    SegTree() {}
    SegTree(int N) {
        n = N;
        st.resize(4 * n + 5);
        left.resize(4 * n + 5);
        right.resize(4 * n + 5 );
        rep(i, 0, n - 1) { update(1, 0, n - 1, i, i, 1); }
    }
    int lc(int x) { return 2 * x; }
    int rc(int x) { return 2 * x + 1; }
    void pushup(int x) {
        st[x] = st[lc(x)] + st[rc(x)];
        if (right[lc(x)] && left[rc(x)]) { st[x]--; }
        left[x] = left[lc(x)], right[x] = right[rc(x)];
    }
    void update(int x, int tl, int tr, int l, int r, int v) {
        if (tl > tr || tl > r || l > tr) { return; }
        if (l <= tl && tr <= r) { left[x] = right[x] = st[x] = v; }
        else {
            int m = (tl + tr) / 2;
            update(lc(x), tl, m, l, r, v);
            update(rc(x), m + 1, tr, l, r, v);
            pushup(x);
        }
    }
    int query(int x, int tl, int tr, int l, int r) {
        if (tl > tr || tl > r || l > tr) { return 0; }
        if (l <= tl && tr <= r) { return st[x]; }
        int m = (tl + tr) / 2;
        return query(lc(x), tl, m, l, r) + query(rc(x), m + 1, tr, l, r);
    }
    void update(int l, int r) { update(1, 0, n - 1, l, r, 0); }
    int query(int l, int r) { return query(1, 0, n - 1, l, r); }
};

const int mx = 100005;
vi a[mx];

void solve() {
    int n, mx = -1;
    cin >> n;
    SegTree st(n);
    rep(i, 0, n - 1) {
        int x;
        cin >> x;
        mx = max(mx, x);
        a[x].pb(i);
    }
    vi comp(mx + 1);
    rep(i, 1, mx) {
        for (auto &j : a[i]) { st.update(j, j); }
        comp[i] = st.query(0, n - 1);
    }
    for (int i = 1; i <= mx; i++) {
        ll val = 1;
        for (int j = i; j <= mx; j += i) { val += comp[j]; }
        cout << val << " ";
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
    for (int TT = 1; TT <= tt; TT++) { solve(); cout << " \n"[TT != tt]; }
}
