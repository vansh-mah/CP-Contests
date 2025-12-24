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
ll M;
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
    vector<int> st, lazy;
    int lc(int x) { return x * 2; }
    int rc(int x) { return x * 2 + 1; }
    void pull(int x) { st[x] = (st[lc(x)] + st[rc(x)]) % M; }
    void push(int x) {
        if (lazy[x] == 1) return;
        st[lc(x)] = (1ll * st[lc(x)] * lazy[x]) % M;
        st[rc(x)] = (1ll * st[rc(x)] * lazy[x]) % M;
        lazy[lc(x)] = (1ll * lazy[lc(x)] * lazy[x]) % M;
        lazy[rc(x)] = (1ll * lazy[rc(x)] * lazy[x]) % M;
        lazy[x] = 1;
    }
    void build(int x, int tl, int tr) {
        if (tl > tr) return;
        if (tl == tr) return void(st[x] = 1);
        int m = (tl + tr) / 2;
        build(lc(x), tl, m), build(rc(x), m + 1, tr);
        pull(x);
    }
    void update(int x, int tl, int tr, int l, int r, int q) {
        if (tr < tl || r < tl || tr < l) return;
        if (tl < tr) push(x);
        if (l <= tl && tr <= r) {
            st[x] = (1ll * st[x] * q) % M;
            lazy[x] = (1ll * lazy[x] * q) % M;
            return;
        }
        int m = (tl + tr) / 2;
        update(lc(x), tl, m, l, r, q), update(rc(x), m + 1, tr, l, r, q);
        pull(x);
    }
    int query(int x, int tl, int tr, int l, int r) {
        if (tr < tl || r < tl || tr < l) { return 0; }
        if (tl < tr) push(x);
        if (l <= tl && tr <= r) return st[x];
        int m = (tl + tr) / 2;
        return (query(lc(x), tl, m, l, r) + query(rc(x), m + 1, tr, l, r)) % M;
    }
public:
    SeggsTree() {}
    SeggsTree(int _n): n(_n), N(4 * _n) {
        st.resize(4 * n + 5), lazy.assign(4 * n + 5, 1);
        build(1, 0, n - 1);
    }
    void update(int l, int r, int q) { update(1, 0, n - 1, l, r, q); }
    int query(int l, int r) { return query(1, 0, n - 1, l, r); }
};


int foo(vi a, int k) {
    if (!a.size()) return 0;
    int n = a.size(), ret = 0;
    SeggsTree st(n + 5);
    rep(i, 1, n) {
        st.update(max(0, i - k), i - 1, a[i - 1]);
        ret = (ret + st.query(max(0, i - k), i - 1)) % M;
    }
    return ret;
}

void solve() {
    int n, k, x, ans = 0;
    cin >> n >> k >> M;
    vi a;
    rep(i, 1, n) {
        cin >> x;
        if (!x) {
            ans = (ans + foo(a, k)) % M;
            a.clear();
        }
        else a.pb(x);
    }
    cout << (ans + foo(a, k)) % M;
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
    for (int TT = 1; TT <= tt; TT++) { solve(); cout << " \n"[TT != tt]; }
}
