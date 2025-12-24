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
    vector<ll> st, lazy;
    int lc(int x) { return x << 1; }
    int rc(int x) { return x << 1 | 1; }
    void pull(int x) { st[x] = max(st[lc(x)], st[rc(x)]); }
    void push(int x) {
        if (!lazy[x]) { return; }
        st[lc(x)] = max(st[lc(x)], lazy[x]);
        st[rc(x)] = max(st[rc(x)], lazy[x]);
        lazy[lc(x)] = max(lazy[lc(x)], lazy[x]);
        lazy[rc(x)] = max(lazy[rc(x)], lazy[x]);
        lazy[x] = 0;
    }
    void update(int x, int tl, int tr, int l, int r, ll q) {
        if (tr < tl || r < tl || tr < l) return;
        if (tl < tr) push(x);
        if (l <= tl && tr <= r) {
            st[x] = max(st[x], q);
            lazy[x] = max(lazy[x], q);
            return;
        }
        int m = (tl + tr) / 2;
        update(lc(x), tl, m, l, r, q), update(rc(x), m + 1, tr, l, r, q);
        pull(x);
    }
    int query(int x, int tl, int tr, int l, int r) {
        if (tr < tl || r < tl || tr < l) return 0;
        if (tl < tr) push(x);
        if (l <= tl && tr <= r) return st[x];
        int m = (tl + tr) / 2;
        return max(query(lc(x), tl, m, l, r), query(rc(x), m + 1, tr, l, r));
    }
public:
    SeggsTree() {}
    SeggsTree(int _n): n(_n), N(4 * _n) { st.assign(4 * n + 5, 0), lazy.assign(4 * n + 5, 0); }
    void update(int l, int r, ll q) { update(1, 0, n - 1, l, r, q); }
    int query(int l, int r) { return query(1, 0, n - 1, l, r); }
};


void solve() {
    ll n, l, r;
    cin >> n >> l >> r;
    vl a(n + 1);
    rep(i, 1, n) {
        cin >> a[i];
        a[i] += a[i - 1];
    }
    SeggsTree dp(n + 1);
    rep(i, 1, n) {
        ll val = dp.query(i - 1, i - 1);
        dp.update(i, i, val);
        int x = -1, y = -1, lo, hi, mid;
        lo = i, hi = n;
        while (lo <= hi) {
            mid = (lo + hi) / 2;
            if (a[mid] - a[i - 1] >= l) x = mid, hi = mid - 1;
            else lo = mid + 1;
        }
        lo = i, hi = n;
        while (lo <= hi) {
            mid = (lo + hi) / 2;
            if (a[mid] - a[i - 1] <= r) y = mid, lo = mid + 1;
            else hi = mid - 1;
        }
        // cout << i << " " << x << " " << y << "\n";
        if (x != -1) dp.update(x, y, val + 1);
    }
    cout << dp.query(n, n);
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
