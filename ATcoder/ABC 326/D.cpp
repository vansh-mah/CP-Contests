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
#define vvb vector<vector<bool>>
#define vvvi vector<vector<vector<int>>>
#define vvvl vector<vector<vector<ll>>>
#define YES cout << "Yes\n";
#define NO cout << "No\n";
ll M = 998244353;

//----------------------Template-----------------------//
ll getrandom(int range)
{
    random_device dev;
    mt19937 rng(dev());
    uniform_int_distribution<mt19937::result_type> dist6(0, range);
    return dist6(rng);
}
ll gcd(ll XX, ll YY) { return YY == 0 ? XX : gcd(YY, XX % YY);}
ll exppow(ll XX, ll YY)
{
    XX %= M;
    ll ret = 1;
    while (YY > 0) {
        if (YY % 2)
            ret = (ret * XX) % M;
        XX = (XX * XX) % M;
        YY /= 2;
    }
    return ret;
}
ll fracmod(ll XX, ll YY)
{
    ll ZZ = gcd(XX, YY);
    XX = XX / ZZ;
    YY = YY / ZZ;
    return (XX * exppow(YY, M - 2)) % M;
}
struct DisjSet {
    int n;
    vi p, sz;
    DisjSet() {}
    DisjSet(int N)
    {
        n = N;
        p.resize(n);
        sz.assign(n, 1);
        rep(i, 0, n - 1) p[i] = i;
    }
    int find(int u)
    {
        if (p[u] != u)
            p[u] = find(p[u]);
        return p[u];
    }
    bool issame(int u, int v) { return find(u) == find(v); }
    void merge(int u, int v)
    {
        int x = find(u), y = find(v);
        if (x == y)
            return;
        if (sz[x] > sz[y])
            p[y] = x, sz[x] += sz[y];
        else
            p[x] = y, sz[y] += sz[x];
        return;
    }
};
struct SegTree {
    int n;
    vi st, lazy;
    SegTree() {}
    SegTree(int N)
    {
        n = N;
        st.assign(8 * n, 0);
        lazy.assign(8 * n, 0);
    }
    SegTree(vi &a)
    {
        n = a.size();
        st.resize(8 * n);
        lazy.resize(8 * n);
        build(1, 0, n - 1, a);
    }
    int lc(int x) { return 2 * x; }
    int rc(int x) { return 2 * x + 1; }
    void build(int x, int l, int r, vi &a)
    {
        if (l > r)
            return;
        if (l == r)
            st[x] = a[l], lazy[x] = 0;
        else
        {
            int m = (l + r) / 2;
            build(lc(x), l, m, a);
            build(rc(x), m + 1, r, a);
            st[x] = min(st[lc(x)], st[rc(x)]), lazy[x] = 0;
        }

    }
    void pushdown(int x)
    {
        if (!lazy[x])
            return;
        st[lc(x)] += lazy[x];
        lazy[lc(x)] += lazy[x];
        st[rc(x)] += lazy[x];
        lazy[rc(x)] += lazy[x];
        lazy[x] = 0;
    }
    void pushup(int x) { st[x] = st[lc(x)] + st[rc(x)]; }
    void update(int x, int tl, int tr, int l, int r, int v)
    {
        pushdown(x);
        if (tl > tr || tl > r || tr < l)
            return;
        if (tl >= l && tr <= r)
        {
            st[x] += v, lazy[x] += v;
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
    int query(int x, int tl, int tr, int l, int r)
    {
        pushdown(x);
        if (tl > tr || tl > r || tr < l)
            return INF;
        if (tl >= l && tr <= r)
            return st[x];
        int m = (tl + tr) / 2;
        return min(query(lc(x), tl, m, l, r), query(rc(x), m + 1, tr, l, r));
    }
    void update(int l, int r, int v) { update(1, 0, n - 1, l, r, v); }
    int query(int l, int r) { return query(1, 0, n - 1, l, r); }
};
struct BIT {
    int n;
    vi bit;
    BIT() {}
    BIT(int N)
    {
        n = N + 1;
        bit.assign(n, 0);
    }
    BIT(vi &arr)
    {
        n = arr.size() + 1;
        bit.assign(n, 0);
        rep(i, 0, arr.size() - 1) add(i + 1, arr[i]);
    }
    void add(int i, int v)
    {
        i++;
        while (i < n)
        {
            bit[i] += v;
            i += i & -i;
        }
    }
    int sum(int i)
    {
        i++;
        int ret = 0;
        while (i > 0)
        {
            ret += bit[i];
            i -= i & -i;
        }
        return ret;
    }
    int sum(int l, int r) { return sum(r) - sum(l - 1); }
};

//--------------------Template-------------------------//

int n;
string r, c;
vector<string> a;
vvb row, column;

void pt()
{
    cout << "Yes\n";
    rep(i, 0, n - 1) cout << a[i] << "\n";
    return;
}

bool check()
{
    int sum = n * 6;
    rep(i, 0, n - 1) rep(j, 0, 2) sum -= row[i][j] + column[i][j];
    vi fr(n, n + 1), fc(n, n + 1);
    rep(i, 0, n - 1) rep(j, 0, n - 1)
    {
        if (a[i][j] != '.')
        {
            fr[i] = j;
            break;
        }
    }
    rep(j, 0, n - 1) rep(i, 0, n - 1)
    {
        if (a[i][j] != '.')
        {
            fc[j] = i;
            break;
        }
    }
    vvb tr = row, tc = column;
    vpi changed;
    rep(i, 0, n - 1) rep(j, 0, n - 1)
    {
        if (a[i][j] != '.' || fr[i] > j || fc[j] > i)
            continue;
        rep(k, 0, 2)
        {
            if (!tr[i][k] && !tc[j][k])
            {
                changed.pb({i, j});
                tr[i][k] = tc[j][k] = 1;
                a[i][j] = 'A' + k;
                sum -= 2;
                break;
            }
        }
    }
    if (!sum)
        return 1;
    for (auto &x : changed)
        a[x.first][x.second] = '.';
    return 0;
}

void reccol(int i)
{
    if (i == n)
    {
        if (check())
        {
            pt();
            exit(0);
        }
        return;
    }
    rep(j, 0, n - 1)
    {
        if (a[j][i] != '.')
        {
            if (a[j][i] == c[i])
                reccol(i + 1);
            break;
        }
        if (row[j][c[i] - 'A'] || column[i][c[i] - 'A'])
            continue;
        a[j][i] = c[i];
        row[j][c[i] - 'A'] = column[i][c[i] - 'A'] = 1;
        reccol(i + 1);
        a[j][i] = '.';
        row[j][c[i] - 'A'] = column[i][c[i] - 'A'] = 0;
    }
}

void recrow(int i)
{
    if (i == n)
        return reccol(0);
    rep(j, 0, n - 1)
    {
        if (row[i][r[i] - 'A'] || column[j][r[i] - 'A'])
            continue;
        a[i][j] = r[i];
        row[i][r[i] - 'A'] = column[j][r[i] - 'A'] = 1;
        recrow(i + 1);
        a[i][j] = '.';
        row[i][r[i] - 'A'] = column[j][r[i] - 'A'] = 0;
    }
    return;
}

void solve()
{
    cin >> n >> r >> c;
    a.assign(n, string(n, '.'));
    row.assign(n, vb(3, 0));
    column.assign(n, vb(3, 0));
    recrow(0);
    cout << "No";
}

int main()
{
    cin.sync_with_stdio(false);
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

#ifndef ONLINE_JUDGE
    freopen("input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);
#endif

    int tt = 1;
    // cin >> tt;
    for (int TT = 1; TT <= tt; TT++)
    {
        solve();
        cout << "\n";
    }
}
