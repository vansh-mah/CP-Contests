#include <bits/stdc++.h>

using namespace std;

#define ll long long
#define INF 1e18
#define pb push_back()
#define rep(a, b, c) for (int(a) = (b); (a) <= (c); ++(a))
#define irep(a, b, c) for (int(a) = (b); (a) >= (c); --(a))
#define pi pair<int, int>
#define pl pair<ll, ll>
#define vi vector<int>
#define vl vector<ll>
#define vpi vector<pair<int, int>>
#define vpl vector<pair<ll, ll>>
#define vvi vector<vector<int>>
#define vvl vector<vector<ll>>
ll M = 1e9 + 7;

int a[100001];
pi st[400020];
bool lazy[400020];
string s;

void build(int node, int l, int r)
{
    if (l > r)
        return;
    if (l == r)
    {
        st[node].second = a[l];
        if (s[l] == '1')
            st[node].first = a[l];
        else
            st[node].first = 0;
        return;
    }
    int mid = (l + r) >> 1;
    build(2 * node, l, mid);
    build(2 * node + 1, mid + 1, r);
    st[node].first = st[2 * node].first ^ st[2 * node + 1].first;
    st[node].second = st[2 * node].second ^ st[2 * node + 1].second;
    return;
}

void update(int node, int tl, int tr, int l, int r)
{
    if (lazy[node])
    {
        st[node].first ^= st[node].second;
        lazy[node] ^= 1;
        if (tl != tr)
        {
            lazy[2 * node] ^= 1;
            lazy[2 * node + 1] ^= 1;
        }
    }
    if (tl > tr || tr < l || tl > r)
        return;
    if (tl >= l && tr <= r)
    {
        st[node].first ^= st[node].second;
        if (tl != tr)
        {
            lazy[2 * node] ^= 1;
            lazy[2 * node + 1] ^= 1;
        }
        return;
    }
    int mid = (tl + tr) >> 1;
    update(2 * node, tl, mid, l, r);
    update(2 * node + 1, mid + 1, tr, l, r);
    st[node].first = st[2 * node].first ^ st[2 * node + 1].first;
    return;
}

void solve()
{
    int n;
    cin >> n;
    rep(i, 1, n) cin >> a[i];
    cin >> s;
    s = "$" + s;
    build(1, 1, n);
    memset(lazy, 0, sizeof(lazy));
    int q;
    cin >> q;
    rep(i, 1, q)
    {
        int k;
        cin >> k;
        if (k == 1)
        {
            int l, r;
            cin >> l >> r;
            update(1, 1, n, l, r);
        }
        else
        {
            int x;
            cin >> x;
            if (x == 1)
                cout << st[1].first << " ";
            else
                cout << (st[1].first ^ st[1].second) << " ";
        }
    }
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

    int t;
    cin >> t;
    for (int T = 1; T <= t; T++)
    {
        solve();
        cout << "\n";
    }
}
