#include <bits/stdc++.h>

#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace __gnu_pbds;
#define ordered_set tree<int, null_type,less<int>, rb_tree_tag,tree_order_statistics_node_update>

using namespace std;
#define ll unsigned long long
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
const ll M = 1000000007;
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

class SeggsTree {
private:
    int n, N;
    vector<ll> st;
    int lc(int x) { return x << 1; }
    int rc(int x) { return x << 1 | 1; }
    void pull(int x) { st[x] = st[lc(x)] + st[rc(x)]; }
    void update(int x, int tl, int tr, int i, int q) {
        if (tr < tl || i < tl || tr < i) return;
        if (tl == tr) return (void)(st[x] = q);
        int m = (tl + tr) / 2;
        update(lc(x), tl, m, i, q), update(rc(x), m + 1, tr, i, q);
        pull(x);
    }
    ll query(int x, int tl, int tr, int l, int r) {
        if (tr < tl || r < tl || tr < l) return 0;
        if (l <= tl && tr <= r) return st[x];
        int m = (tl + tr) / 2;
        return query(lc(x), tl, m, l, r) + query(rc(x), m + 1, tr, l, r);
    }
public:
    SeggsTree() {}
    SeggsTree(int _n): n(_n), N(4 * _n) { st.assign(4 * n + 5, 0); }
    void update(int i, int q) { update(1, 0, n - 1, i, q); }
    ll query(int l, int r) { return query(1, 0, n - 1, l, r); }
};

ll pp[20];

void solve() {
    ll n, x, ans = 0, mn, mx;
    cin >> n >> x;
    mn = pp[x - 1], mx = pp[x] - 1;
    vl a(n), pos(n);
    vpl b(n);
    SeggsTree st(n);
    rep(i, 0, n - 1) {
        cin >> a[i];
        b[i] = {a[i], i};
    }
    sort(b.begin(), b.end());
    rep(i, 0, n - 1) pos[b[i].second] = i;
    auto foo = [&](ll v) -> pl {
        if (v >= mx) return {0, 0};
        if (v >= mn) return {0, mx - v};
        return {mn - v, mx - v};
    };
    rep(i, 0, n - 1) {
        pl range = foo(a[i]);
        ll l = range.first, r = range.second;
        int lo = 0, hi = n - 1, mid, p = -1, q = -1;
        while (lo <= hi) {
            mid = (lo + hi) / 2;
            if (b[mid].first >= l) p = mid, hi = mid - 1;
            else lo = mid + 1;
        }
        lo = 0, hi = n - 1;
        while (lo <= hi) {
            mid = (lo + hi) / 2;
            if (b[mid].first <= r) q = mid, lo = mid + 1;
            else hi = mid - 1;
        }
        if (p != -1 && q != -1 && p <= q) ans += 1ll * st.query(p, q) * (n - i);
        st.update(pos[i], i + 1);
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

    pp[0] = 1;
    rep(i, 1, 18) pp[i] = pp[i - 1] * 10;
    pp[19] = LLONG_MAX;

    int tt = 1;
    cin >> tt;
    for (int TT = 1; TT <= tt; TT++) { solve(); cout << " \n"[TT != tt]; }
}
