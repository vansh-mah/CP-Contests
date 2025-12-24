#include <bits/stdc++.h>

#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace __gnu_pbds;
#define ordered_set tree<int, null_type,less<int>, rb_tree_tag,tree_order_statistics_node_update>

using namespace std;
#define ll long long
#define ull unsigned long long
#define INF 1e9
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
ll M = 1000000103;

//---------------------------------------------//
ll getrandom(int range)
{
    random_device dev;
    mt19937 rng(dev());
    uniform_int_distribution<mt19937::result_type> dist6(0, range);
    return dist6(rng);
}
ll gcd(ll XX, ll YY) { return YY == 0 ? XX : gcd(YY, XX % YY);}
ll exppow(ll XX, ll YY, ll MM = M)
{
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
ll fracmod(ll XX, ll YY, ll MM = M)
{
    ll ZZ = gcd(XX, YY);
    XX = XX / ZZ;
    YY = YY / ZZ;
    return (XX * exppow(YY, MM - 2, MM)) % MM;
}
struct DisjSet {
    int n;
    vi p, r;
    DisjSet() {};
    DisjSet(int N) {
        n = N;
        p.resize(n);
        r.resize(n);
        rep(i, 0, n - 1) {
            p[i] = i;
            r[i] = 0;
        }
    }
    int find(int u) {
        if (p[u] != u) {
            p[u] = find(p[u]);
        }
        return p[u];
    }
    void merge(int u, int v) {
        int x = find(u), y = find(v);
        if (x != y) {
            if (r[x] > r[y]) {
                p[y] = x;
            }
            else if (r[y] > r[x]) {
                p[x] = y;
            }
            else {
                p[x] = y;
                r[y]++;
            }
        }
    }
};
// struct SegTree {
//     int n;
//     vl st, lazy;
//     SegTree() {}
//     SegTree(int N)
//     {
//         n = N;
//         st.assign(6 * n, 0);
//         lazy.assign(6 * n, 0);
//     }
//     SegTree(vi &a) {
//         n = a.size();
//         st.assign(6 * n, 0);
//         lazy.assign(6 * n, 0);
//         rep(i, 0, n - 1) {
//             update(i, i, a[i]);
//         }
//     }
//     int lc(int x) { return 2 * x; }
//     int rc(int x) { return 2 * x + 1; }
//     void pushdown(int x)
//     {
//         st[lc(x)] += lazy[x];
//         lazy[lc(x)] += lazy[x];
//         st[rc(x)] += lazy[x];
//         lazy[rc(x)] += lazy[x];
//         lazy[x] = 0;
//     }
//     void pushup(int x) { st[x] = min(st[lc(x)], st[rc(x)]); }
//     void update(int x, int tl, int tr, int l, int r, ll v)
//     {
//         if (tl > tr || tl > r || tr < l) {
//             return;
//         }
//         if (lazy[x]) {
//             pushdown(x);
//         }
//         if (tl >= l && tr <= r)
//         {
//             st[x] += v;
//             lazy[x] += v;
//             pushdown(x);
//         }
//         else
//         {
//             int m = (tl + tr) / 2;
//             update(lc(x), tl, m, l, r, v);
//             update(rc(x), m + 1, tr, l, r, v);
//             pushup(x);
//         }
//     }
//     ll query(int x, int tl, int tr, int l, int r)
//     {
//         if (tl > tr || tl > r || tr < l) {
//             return INF;
//         }
//         if (lazy[x]) {
//             pushdown(x);
//         }
//         if (tl >= l && tr <= r) {
//             return st[x];
//         }
//         int m = (tl + tr) / 2;
//         return min(query(lc(x), tl, m, l, r), query(rc(x), m + 1, tr, l, r));
//     }
//     void update(int l, int r, int v) { update(1, 0, n - 1, l, r, v); }
//     ll query(int l, int r) { return query(1, 0, n - 1, l, r); }
// };
struct BIT {
    int n;
    vi bit;
    BIT(int N)
    {
        n = N + 1;
        bit.assign(n, 0);
    }
    BIT(vi &arr)
    {
        n = arr.size() + 1;
        bit.assign(n, 0);
        rep(i, 0, arr.size() - 1) {
            add(i + 1, arr[i]);
        }
    }
    void add(int i, int v)
    {
        i++;
        while (i < n) {
            bit[i] += v;
            i += i & -i;
        }
    }
    int sum(int i)
    {
        i++;
        int ret = 0;
        while (i > 0) {
            ret += bit[i];
            i -= i & -i;
        }
        return ret;
    }
    int sum(int l, int r) { return sum(r) - sum(l - 1); }
};

void modmul(int &XX, int YY, int MM = M) { XX = (XX * YY) % MM; }
void modadd(int &XX, int YY, int MM = M) { XX = (((XX + YY) % MM) + MM) % MM;}
void modmul(ll &XX, ll YY, ll MM = M) { XX = (XX * YY) % MM; }
void modadd(ll &XX, ll YY, ll MM = M) { XX = (((XX + YY) % MM) + MM) % MM;}

//---------------------------------------------//

ll p = 31;
ll pp[1000005];
vl pref, suf;

struct SegTree {
    int n;
    vl st, lazy;
    SegTree() {}
    SegTree(int N)
    {
        n = N;
        st.assign(8 * n, 0);
        lazy.assign(8 * n, 0);
    }
    SegTree(vl &a) {
        n = a.size();
        st.assign(8 * n, 0);
        lazy.assign(8 * n, 0);
        rep(i, 0, n - 1) {
            update(i, i, a[i]);
        }
    }
    int lc(int x) { return 2 * x; }
    int rc(int x) { return 2 * x + 1; }
    void pushdown(int x)
    {
        modadd(st[lc(x)], lazy[x]);
        modadd(lazy[lc(x)], lazy[x]);
        modadd(st[rc(x)], lazy[x]);
        modadd(lazy[rc(x)], lazy[x]);
        lazy[x] = 0;
    }
    void pushup(int x) { st[x] = (st[lc(x)] + st[rc(x)]) % M; }
    void update(int x, int tl, int tr, int l, int r, ll v)
    {
        if (tl > tr || tl > r || tr < l) {
            return;
        }
        if (lazy[x]) {
            pushdown(x);
        }
        if (tl >= l && tr <= r)
        {
            modadd(st[x], v);
            modadd(lazy[x], v);
            pushdown(x);
        }
        else
        {
            int m = (tl + tr) / 2;
            update(lc(x), tl, m, l, r, v);
            update(rc(x), m + 1, tr, l, r, v);
            pushup(x);
        }
    }
    ll query(int x, int tl, int tr, int l, int r)
    {
        if (tl > tr || tl > r || tr < l) {
            return 0;
        }
        if (lazy[x]) {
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

void calc(string s) {
    int n = s.length();
    pp[0] = 1;
    rep(i, 1, n) {
        pp[i] = (pp[i - 1] * p) % M;
    }
    pref.assign(n + 2, 0);
    suf.assign(n + 2, 0);
    rep(i, 0, n - 1) {
        pref[i + 1] = (pref[i] + (pp[i] * (s[i] - 'a' + 1)) % M) % M;
    }
    irep(i, n - 1, 0) {
        suf[i + 1] = (suf[i + 2] + (pp[n - 1 - i] * (s[i] - 'a' + 1)) % M) % M;
    }
}

void solve() {
    int n, q;
    string s;
    cin >> n >> q >> s;
    calc(s);
    SegTree l(pref), r(suf);
    while (q--) {
        int t;
        cin >> t;
        if (t == 1) {
            int i;
            char c;
            cin >> i >> c;
            l.update(i, n, -(pp[i - 1] * (s[i - 1] - 'a' + 1)) % M);
            r.update(1, i, -(pp[n - 1 - i + 1] * (s[i - 1] - 'a' + 1)) % M);
            s[i - 1] = c;
            l.update(i, n, (pp[i - 1] * (s[i - 1] - 'a' + 1)) % M);
            r.update(1, i, (pp[n - 1 - i + 1] * (s[i - 1] - 'a' + 1)) % M);
        }
        else {
            int x, y;
            cin >> x >> y;
            x--, y--;
            if (x == y) {
                cout << "Yes\n";
            }
            else if (x + 1 == y) {
                if (s[x] == s[y]) {
                    cout << "Yes\n";
                }
                else {
                    cout << "No\n";
                }
            }
            else {
                int m = (y - x + 1) / 2;
                ll a = ((l.query(x + m, x + m) - l.query(x, x)) % M + M) % M;
                ll b = ((r.query(y - m + 2, y - m + 2) - r.query(y + 2, y + 2)) % M + M) % M;
                if (x < n - 1 - y) {
                    a = (a * pp[n - 1 - y - x]) % M;
                }
                else {
                    b = (b * pp[x - n + 1 + y]) % M;
                }
                if (a == b) {
                    cout << "Yes\n";
                }
                else {
                    cout << "No\n";
                }
            }
        }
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
    for (int TT = 1; TT <= tt; TT++) {
        solve();
        cout << "\n";
    }
}
