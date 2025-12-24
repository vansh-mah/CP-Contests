#include <bits/stdc++.h>

#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace __gnu_pbds;
#define ordered_set tree<int, null_type,less<int>, rb_tree_tag,tree_order_statistics_node_update>

using namespace std;
#define ll long long
#define ld long double
#define ull unsigned long long
#define INF 1e18
#define pb push_back
#define pr pop_back
#define rep(a, b, c) for (int(a) = (b); (a) <= (c); ++(a))
#define irep(a, b, c) for (int(a) = (b); (a) >= (c); --(a))
#define all(a) (a).begin(),(a).end()
#define rall(a) (a).rbegin(),(a).rend()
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
const ll M = 998244353;
const ld EPS = 1e-9;

//---------------------------------------------//
ll gcd(ll X, ll Y) { return !Y ? X : gcd(Y, X % Y);}
ll lcm(ll X, ll Y) { return X * Y / gcd(X, Y); }
ll exppow(ll X, ll Y) { ll R = 1; X %= M; while (Y > 0) { if (Y % 2) { R = (R * X) % M; } X = (X * X) % M, Y /= 2; } return R; }
ll fracmod(ll X, ll Y) { ll Z = gcd(X, Y); X /= Z; Y /= Z; return (X * exppow(Y, M - 2)) % M; }
int random(int l, int r) {
    mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());
    return uniform_int_distribution<int>(l, r)(rng);
}

//---------------------------------------------//

struct late {
    ll a, b;
    late(): a(0), b(0) {}
    late(ll A, ll B): a(A % M), b(B % M) {}
    late operator+(const late& x) { return late(a + x.a, b + x.b); }
    bool to_prop() { return a || b; }
};
struct node {
    ll a, b, c, sz;
    node(): a(0), b(0), c(0), sz(0) {}
    node(ll A, ll B, ll C, ll SZ): a(A % M), b(B % M), c(C % M), sz(SZ) {}
    void prop(late& x) {
        c = (c + b * x.a) % M;
        c = (c + a * x.b) % M;
        c = (c + sz * ((x.a * x.b) % M)) % M;
        a = (a + sz * x.a) % M;
        b = (b + sz * x.b) % M;
    }
    node operator+(const node& x) { return node(a + x.a, b + x.b, c + x.c, sz + x.sz); }
};

vi a, b;
vector<node> st;
vector<late> lazy;

int lc(int x) { return 2 * x; }
int rc(int x) { return 2 * x + 1; }
void pull(int x) { st[x] = st[lc(x)] + st[rc(x)]; }
void prop(int x) {
    st[lc(x)].prop(lazy[x]);
    st[rc(x)].prop(lazy[x]);
    lazy[lc(x)] = lazy[lc(x)] + lazy[x];
    lazy[rc(x)] = lazy[rc(x)] + lazy[x];
    lazy[x].a = lazy[x].b = 0;
}

void build(int x, int tl, int tr) {
    if (tl > tr) return;
    if (tl == tr) {
        st[x] = node(a[tl], b[tl], 1ll * a[tl] * b[tl], 1);
        return;
    }
    int m = (tl + tr) / 2;
    build(lc(x), tl, m), build(rc(x), m + 1, tr);
    pull(x);
}

void upd(int x, int tl, int tr, int l, int r, late& v) {
    if (tl > tr || tl > r || l > tr) return;
    if (tl < tr && lazy[x].to_prop()) prop(x);
    if (l <= tl && tr <= r) {
        st[x].prop(v);
        lazy[x] = lazy[x] + v;
        if (tl < tr) prop(x);
        return;
    }
    int m = (tl + tr) / 2;
    upd(lc(x), tl, m, l, r, v), upd(rc(x), m + 1, tr, l, r, v);
    pull(x);
}

ll query(int x, int tl, int tr, int l, int r) {
    if (tl > tr || tl > r || l > tr) return 0;
    if (tl < tr && lazy[x].to_prop()) prop(x);
    if (l <= tl && tr <= r) { return st[x].c; }
    int m = (tl + tr) / 2;
    return (query(lc(x), tl, m, l, r) + query(rc(x), m + 1, tr, l, r)) % M;
}

void solve() {
    int n, q;
    cin >> n >> q;
    a.resize(n + 5), b.resize(n + 5);
    st.assign(4 * n + 5, node()), lazy.assign(4 * n + 5, late());
    rep(i, 0, n - 1) cin >> a[i];
    rep(i, 0, n - 1) cin >> b[i];
    build(1, 0, n - 1);
    while (q--) {
        int t, l, r, x;
        cin >> t >> l >> r;
        l--, r--;
        if (t != 3) {
            cin >> x;
            late v = late();
            if (t == 1) v.a = x;
            else v.b = x;
            upd(1, 0, n - 1, l, r, v);
        }
        else cout << query(1, 0, n - 1, l, r) << "\n";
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
    for (int TT = 1; TT <= tt; TT++) { solve(); cout << " \n"[TT != tt]; }
}
