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
ll gcd(ll XX, ll YY) { return YY == 0 ? XX : gcd(YY, XX % YY);}
ll exppow(ll XX, ll YY, ll MM = M) {
    XX %= MM;
    ll ret = 1;
    while (YY > 0) {
        if (YY % 2)
            ret = (ret * XX) % MM;
        XX = (XX * XX) % MM;
        YY /= 2;
    }
    return ret;
}
ll fracmod(ll XX, ll YY, ll MM = M) {
    ll ZZ = gcd(XX, YY);
    XX = XX / ZZ;
    YY = YY / ZZ;
    return (XX * exppow(YY, MM - 2, MM)) % MM;
}

void modmul(int &XX, int YY, int MM = M) { XX = (XX * YY) % MM; }
void modadd(int &XX, int YY, int MM = M) { XX = (((XX + YY) % MM) + MM) % MM;}
void modmul(ll &XX, ll YY, ll MM = M) { XX = (XX * YY) % MM; }
void modadd(ll &XX, ll YY, ll MM = M) { XX = (((XX + YY) % MM) + MM) % MM;}

//---------------------------------------------//

struct SegTree {
    int n;
    vl st, lazy;
    SegTree() {}
    SegTree(int N) {
        n = N;
        st.assign(4 * n, 0);
        lazy.assign(4 * n, 0);
    }
    SegTree(vi a) {
        n = a.size();
        st.assign(4 * n, 0);
        lazy.assign(4 * n, 0);
        rep(i, 0, n - 1) {
            update(i, i, a[i]);
        }
    }
    int lc(int x) { return 2 * x; }
    int rc(int x) { return 2 * x + 1; }
    void pushdown(int x) {
        modadd(st[lc(x)], lazy[x]);
        modadd(lazy[lc(x)], lazy[x]);
        modadd(st[rc(x)], lazy[x]);
        modadd(lazy[rc(x)], lazy[x]);
        lazy[x] = 0;
    }
    void pushup(int x) { st[x] = (st[lc(x)] + st[rc(x)]) % M; }
    void update(int x, int tl, int tr, int l, int r, ll v) {
        if (tl > tr || tl > r || tr < l) {
            return;
        }
        if (lazy[x] && tl != tr) {
            pushdown(x);
        }
        if (tl >= l && tr <= r) {
            modadd(st[x], v);
            if (tl != tr) {
                modadd(lazy[x], v);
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
            return 0;
        }
        if (lazy[x] && tl != tr) {
            pushdown(x);
        }
        if (tl >= l && tr <= r) {
            return st[x];
        }
        int m = (tl + tr) / 2;
        return (query(lc(x), tl, m, l, r) + query(rc(x), m + 1, tr, l, r)) % M;
    }
    void update(int l, int r, ll v) { update(1, 0, n - 1, l, r, v); }
    ll query(int l, int r) { return query(1, 0, n - 1, l, r); }
};


void solve() {
    int n;
    cin >> n;
    vi a(n), l(n), r(n);
    for (auto &x : a) {
        cin >> x;
    }
    stack<int> s;
    rep(i, 0, n - 1) {
        while (s.size() && a[s.top()] > a[i]) {
            r[s.top()] = i - 1;
            s.pop();
        }
        s.push(i);
    }
    while (s.size()) {
        r[s.top()] = n - 1;
        s.pop();
    }
    irep(i, n - 1, 0) {
        while (s.size() && a[s.top()] > a[i]) {
            l[s.top()] = i + 1;
            s.pop();
        }
        s.push(i);
    }
    while (s.size()) {
        l[s.top()] = 0;
        s.pop();
    }
    vl pref(n + 2, 0), at(n + 2, 0);
    pref[0] = at[0] = 1;
    at[1] = -1;
    rep(i, 0, n - 1) {
        modadd(at[i + 1], at[i]);
        modadd(pref[i + 1], pref[i]);
        ll v = at[l[i]];
        if (i > l[i]) {
            modadd(v, pref[i] - pref[l[i]]);
        }
        modadd(pref[i + 1], v);
        modadd(at[i + 1], v);
        modadd(at[r[i] + 2], -v);
    }
    cout << at[n];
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
        cout << "\n";
    }
}
