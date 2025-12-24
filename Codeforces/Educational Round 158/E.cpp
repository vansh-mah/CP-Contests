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

vector<set<int>> adj;
ll a[500005], dp[500005];
int d[500005];

void dfs1(int u, int p = -1) {
    while (p == -1 && adj[u].size() == 2) {
        int l = *adj[u].begin(), r = *adj[u].rbegin();
        adj[u].clear();
        adj[l].erase(u);
        adj[l].insert(r);
        adj[r].erase(u);
        adj[r].insert(l);
        d[u] = 0;
        u = l;
    }
    auto itr = adj[u].begin();
    while (itr != adj[u].end()) {
        int v = *itr;
        if (v != p && adj[v].size() == 2) {
            int t;
            if (*adj[v].begin() == u) {
                t = *adj[v].rbegin();
            }
            else {
                t = *adj[v].begin();
            }
            adj[v].clear();
            adj[u].erase(v);
            adj[u].insert(t);
            adj[t].erase(v);
            adj[t].insert(u);
            d[v] = 0;
            itr = adj[u].upper_bound(v);
        }
        else {
            if (v != p) {
                dfs1(v, u);
            }
            itr++;
        }
    }
}

void dfs2(int u, int p = -1) {
    dp[u] = a[u];
    for (auto &v : adj[u]) {
        if (v != p) {
            dfs2(v, u);
            dp[u] += max(0ll, dp[v]);
        }
    }
    dp[u] = max(0ll, dp[u]);
}

void dfs3(int u, ll &ans, int p = -1) {
    ll x, y;
    if (p != -1) {
        x = dp[u], y = dp[p];
        dp[p] = a[p], dp[u] = a[u];
        for (auto &v : adj[p]) {
            if (v != u) {
                dp[p] += max(0ll, dp[v]);
            }
        }
        dp[p] = max(0ll, dp[p]);
        for (auto &v : adj[u]) {
            dp[u] += max(0ll, dp[v]);
        }
        dp[u] = max(0ll, dp[u]);
    }
    cout << u + 1 << " " << dp[u] << "\n";
    ans = max(ans, dp[u]);
    for (auto &v : adj[u]) {
        if (v != p) {
            dfs3(v, ans, u);
        }
    }
    if (p != -1) {
        dp[u] = x, dp[p] = y;
    }
}

void solve() {
    int n;
    cin >> n;
    adj.clear();
    adj.resize(n);
    rep(i, 0, n - 1) {
        cin >> a[i];
    }
    rep(i, 1, n - 1) {
        int u, v;
        cin >> u >> v;
        u--, v--;
        d[u]++, d[v]++;
        adj[u].insert(v);
        adj[v].insert(u);
    }
    dfs1(0);
    queue<int> q;
    rep(i, 0, n - 1) {
        if (d[i] == 1 && a[i] < 0) {
            d[i]--;
            q.push(i);
        }
    }
    while (q.size()) {
        int u = q.front();
        q.pop();
        for (auto &v : adj[u]) {
            adj[v].erase(u);
            if (d[v] == 1 && a[v] < 0) {
                d[v]--;
                q.push(v);
            }
        }
        adj[u].clear();
    }
    int root;
    rep(i, 0, n - 1) {
        if (d[i]) {
            root = i;
            break;
        }
    }
    dfs2(root);
    ll ans = 0;
    dfs3(root, ans);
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
    cin >> tt;
    for (int TT = 1; TT <= tt; TT++) {
        solve();
        cout << "\n";
    }
}
