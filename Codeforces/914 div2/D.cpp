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
ll M = 1e9 + 7;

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
    vi st, lazy;
    SegTree() {}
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
        st[lc(x)] = lazy[x];
        lazy[lc(x)] = lazy[x];
        st[rc(x)] = lazy[x];
        lazy[rc(x)] = lazy[x];
        lazy[x] = 0;
    }
    void pushup(int x) { st[x] = max(st[lc(x)], st[rc(x)]); }
    void update(int x, int tl, int tr, int l, int r, int v) {
        if (tl > tr || tl > r || tr < l) {
            return;
        }
        if (lazy[x] && tl != tr) {
            pushdown(x);
        }
        if (tl >= l && tr <= r) {
            st[x] = v;
            if (tl != tr) {
                lazy[x] = v;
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
    int query(int x, int tl, int tr, int l, int r) {
        if (tl > tr || tl > r || tr < l) {
            return -1;
        }
        if (lazy[x] && tl != tr) {
            pushdown(x);
        }
        if (tl >= l && tr <= r) {
            return st[x];
        }
        int m = (tl + tr) / 2;
        return max(query(lc(x), tl, m, l, r), query(rc(x), m + 1, tr, l, r));
    }
    void update(int l, int r, int v) { update(1, 0, n - 1, l, r, v); }
    int query(int l, int r) { return query(1, 0, n - 1, l, r); }
};

void solve() {
    int n;
    cin >> n;
    vi a(n), b(n);
    vvi c(n + 1);
    vector<set<int>> ind(n + 1);
    set<int> indices;
    rep(i, 0, n - 1) {
        cin >> a[i];
        ind[a[i]].insert(i);
        indices.insert(i);
    }
    rep(i, 0, n - 1) {
        cin >> b[i];
        c[b[i]].pb(i);
    }
    SegTree st(a);
    rep(x, 1, n) {
        if (!c[x].size()) {
            continue;
        }
        vi& t = c[x];
        int m = t.size(), r = -1;
        rep(i, 0, m - 1) {
            int j = i;
            while (j < m - 1 && t[j + 1] == t[j] + 1) {
                j++;
            }
            if (t[j] <= r) {
                st.update(t[i], t[j], INF);
                i = j;
                continue;
            }
            r = t[j];
            int v = st.query(t[i], t[j]);
            if (v == x) {
                auto itr = indices.lower_bound(t[i]);
                while (itr != indices.end() && *itr <= t[j]) {
                    auto jtr = itr;
                    jtr++;
                    ind[a[*itr]].erase(*itr);
                    indices.erase(itr);
                    itr = jtr;
                }
            }
            else if (v < x) {
                auto itr = ind[x].upper_bound(t[j]);
                if (itr != ind[x].end() && st.query(t[j] + 1, *itr) == x) {
                    auto ptr = indices.lower_bound(t[i]);
                    while (ptr != indices.end() && *ptr <= *itr) {
                        auto jtr = ptr;
                        jtr++;
                        ind[a[*ptr]].erase(*ptr);
                        indices.erase(ptr);
                        ptr = jtr;
                    }
                    r = *itr;
                }
                else if (itr != ind[x].begin()) {
                    itr--;
                    if (st.query(*itr, t[i] - 1) == x) {
                        auto ptr = indices.lower_bound(*itr);
                        while (ptr != indices.end() && *ptr <= t[j]) {
                            auto jtr = ptr;
                            jtr++;
                            ind[a[*ptr]].erase(*ptr);
                            indices.erase(ptr);
                            ptr = jtr;
                        }
                    }
                    else {
                        cout << "NO";
                        return;
                    }
                    r = t[j];
                }
                else {
                    cout << "NO";
                    return;
                }
            }
            else {
                cout << "NO";
                return;
            }
            st.update(t[i], t[j], INF);
            i = j;
            ind[x].insert(r);
        }
    }
    cout << "YES";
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
