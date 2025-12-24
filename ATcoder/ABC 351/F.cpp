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
int random(int l, int r) {
    mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());
    return uniform_int_distribution<int>(l, r)(rng);
}

//---------------------------------------------//

class SeggsTree {
private:
    int n, N;
    vector<ll> st, ct;
    int lc(int x) { return x << 1; }
    int rc(int x) { return x << 1 | 1; }
    void pull(int x) {
        st[x] = st[lc(x)] + st[rc(x)];
        ct[x] = ct[lc(x)] + ct[rc(x)];
    }
    void update(int x, int tl, int tr, int l, int r, int q) {
        if (tr < tl || r < tl || tr < l) return;
        if (l <= tl && tr <= r) {
            st[x] += q;
            ct[x] = st[x] > 0;
            return;
        }
        int m = (tl + tr) / 2;
        update(lc(x), tl, m, l, r, q), update(rc(x), m + 1, tr, l, r, q);
        pull(x);
    }
    ll query(int x, int tl, int tr, int l, int r) {
        if (tr < tl || r < tl || tr < l) return 0;
        if (l <= tl && tr <= r) return st[x];
        int m = (tl + tr) / 2;
        return query(lc(x), tl, m, l, r) + query(rc(x), m + 1, tr, l, r);
    }
    int get_ct(int x, int tl, int tr, int l, int r) {
        if (tr < tl || r < tl || tr < l) return 0;
        if (l <= tl && tr <= r) return ct[x];
        int m = (tl + tr) / 2;
        return get_ct(lc(x), tl, m, l, r) + get_ct(rc(x), m + 1, tr, l, r);
    }
public:
    SeggsTree() {}
    SeggsTree(int _n): n(_n), N(4 * _n) { st.assign(4 * n + 2, 0), ct.assign(4 * n + 2, 0); }
    void update(int l, int r, int q) { update(1, 0, n - 1, l, r, q); }
    ll query(int l, int r) { return l <= r ? query(1, 0, n - 1, l, r) : 0; }
    int get_ct(int l, int r) { return l <= r ? get_ct(1, 0, n - 1, l, r) : 0; }
};


void solve() {
    int n;
    cin >> n;
    vi a(n);
    SeggsTree st(n);
    map<int, vi> pos;
    rep(i, 0, n - 1) {
        cin >> a[i];
        st.update(i, i, a[i]);
        pos[a[i]].pb(i);
    }
    ll ans = 0;
    for (auto &itr : pos) {
        int val = itr.first;
        vi t = itr.second;
        irep(i, t.size() - 1, 0) {
            ll sum = st.query(0, n - 1) - st.query(0, t[i]);
            int ct = st.get_ct(t[i] + 1, n - 1);
            ans += sum - 1ll * ct * val;
            st.update(t[i], t[i], -val);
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
    for (int TT = 1; TT <= tt; TT++) { solve(); cout << " \n"[TT != tt]; }
}
