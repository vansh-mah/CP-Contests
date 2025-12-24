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
//---------------------------------------------//

vi st, lazy;
void init(int s)
{
    st.assign(8 * s, 0);
    lazy.assign(8 * s, 0);
}
void pushdown(int x)
{
    if (!lazy[x])
        return;
    int l = lazy[x];
    st[2 * x] += l;
    lazy[2 * x] += l;
    st[2 * x + 1] += l;
    lazy[2 * x + 1] += l;
    lazy[x] = 0;
}
void update(int x, int tl, int tr, int l, int r)
{
    if (tl > tr || tl > r || tr < l)
        return;
    if (tl >= l && tr <= r)
    {
        st[x]++;
        lazy[x]++;
        pushdown(x);
    }
    else
    {
        pushdown(x);
        int m = (tl + tr) / 2;
        if (l <= m)
            update(2 * x, tl, m, l, r);
        if (r > m)
            update(2 * x + 1, m + 1, tr, l, r);
        st[x] = max(st[2 * x], st[2 * x + 1]);
    }
}

void solve()
{
    int n, m;
    cin >> n >> m;
    vpi a(n);
    set<int> b;
    unordered_map<int, int> ct;
    for (auto &x : a)
    {
        cin >> x.first >> x.second;
        b.insert(x.first);
        b.insert(x.second);
    }

    int cur = 1;
    for (auto &x : b)
        ct[x] = cur++;

    int ans = 0, s = b.size();
    init(s);
    sort(a.begin(), a.end(), [&](const pi & x, const pi & y) {
        if (x.second == y.second)
            return x.first < y.first;
        return x.second < y.second;
    });
    rep(i, 0, n - 1)
    {
        update(1, 1, s, ct[a[i].first], ct[a[i].second]);
        if (a[i].second < m)
            ans = max(ans, st[1]);
    }

    init(s);
    sort(a.begin(), a.end(), [&](const pi & x, const pi & y) {
        if (x.first == y.first)
            return x.second > y.second;
        return x.first > y.first;
    });
    rep(i, 0, n - 1)
    {
        update(1, 1, s, ct[a[i].first], ct[a[i].second]);
        if (a[i].first > 1)
            ans = max(ans, st[1]);
        // cout << a[i].first << " " << a[i].second << " : "
        //      << st[1] << " " << ans << "\n";
    }

    cout << ans;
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
    cin >> tt;
    for (int TT = 1; TT <= tt; TT++)
    {
        solve();
        cout << "\n";
    }
}
