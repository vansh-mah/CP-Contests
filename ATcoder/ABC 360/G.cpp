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

vi lis(vi& a) {
    int n = a.size();
    vi ans, ret(n, 1);
    ans.pb(a[0]);
    rep(i, 1, n - 1) {
        if (a[i] > ans.back()) ans.pb(a[i]), ret[i] = ans.size();
        else {
            int low = lower_bound(ans.begin(), ans.end(), a[i]) - ans.begin();
            ans[low] = a[i];
            ret[i] = low + 1;
        }
    }
    return ret;
}

vi lds(vi& a) {
    reverse(a.begin(), a.end());
    for (auto &i : a) i = -i;
    int n = a.size();
    vi ans, ret(n, 1);
    ans.pb(a[0]);
    rep(i, 1, n - 1) {
        if (a[i] > ans.back()) ans.pb(a[i]), ret[i] = ans.size();
        else {
            int low = lower_bound(ans.begin(), ans.end(), a[i]) - ans.begin();
            ans[low] = a[i];
            ret[i] = low + 1;
        }
    }
    reverse(a.begin(), a.end());
    reverse(ret.begin(), ret.end());
    for (auto &i : a) i = -i;
    return ret;
}

class SeggsTree {
private:
    int n, N;
    vector<int> st;
    int lc(int x) { return x << 1; }
    int rc(int x) { return x << 1 | 1; }
    void pull(int x) { st[x] = max(st[lc(x)], st[rc(x)]); }
    void update(int x, int tl, int tr, int i, int v) {
        if (tr < tl || i < tl || tr < i) return;
        if (tl == tr) return void(st[x] += v);
        int m = (tl + tr) / 2;
        update(lc(x), tl, m, i, v), update(rc(x), m + 1, tr, i, v);
        pull(x);
    }
    int query(int x, int tl, int tr, int l, int r) {
        if (tr < tl || r < tl || tr < l) { return 0; }
        if (l <= tl && tr <= r) return st[x];
        int m = (tl + tr) / 2;
        return max(query(lc(x), tl, m, l, r), query(rc(x), m + 1, tr, l, r));
    }
public:
    SeggsTree() {}
    SeggsTree(int _n): n(_n), N(4 * _n) { st.assign(4 * n + 2, 0); }
    void update(int i, int v) { update(1, 0, n - 1, i, v); }
    int query(int l, int r) { return query(1, 0, n - 1, l, r); }
};


void solve() {
    int n;
    cin >> n;
    vi a(n);
    for (auto &i : a) cin >> i;
    vi b = a;
    sort(b.begin(), b.end());
    b.resize(distance(b.begin(), unique(b.begin(), b.end())));
    map<int, int> p;
    int ind = 0;
    rep(i, 0, b.size() - 1) {
        ind++;
        if (i && b[i] > b[i - 1] + 1) ind++;
        p[b[i]] = ind;
    }
    for (auto &i : a) i = p[i];
    vi inc = lis(a), dec = lds(a);
    SeggsTree st(ind + 5);
    int ans = 1;
    for (auto &i : inc) ans = max(ans, i);
    rep(i, 1, n - 1) ans = max(ans, dec[i] + 1);
    ans = max(ans, inc[n - 2] + 1);
    irep(i, n - 3, 0) {
        int v = st.query(a[i + 2], a[i + 2]);
        if (dec[i + 2] > v) st.update(a[i + 2], dec[i + 2] - v);
        ans = max(ans, inc[i] + 1 + st.query(a[i] + 2, ind + 1));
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
