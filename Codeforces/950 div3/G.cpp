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

struct node {
    int ct;
    node *nxt[2];
    node() {
        ct = 0;
        nxt[0] = nxt[1] = 0;
    }
};

void ins(node *head, int x) {
    node *cur = head;
    cur->ct++;
    irep(i, 30, 0) {
        int j = 0;
        if ((1 << i) & x) j = 1;
        if (!cur->nxt[j]) cur->nxt[j] = new node();
        cur = cur->nxt[j];
        cur->ct++;
    }
}

void rem(node *head, int x) {
    node *cur = head;
    cur->ct--;
    irep(i, 30, 0) {
        int j = 0;
        if ((1 << i) & x) j = 1;
        cur = cur->nxt[j];
        cur->ct--;
    }
}

void del(node *head) {
    if (!head) return;
    del(head->nxt[0]), del(head->nxt[1]);
    head->nxt[0] = head->nxt[1] = 0;
    delete head;
}

void solve() {
    int n, m, val = 0;
    cin >> n >> m;
    vi a(n), d(n);
    vvvi adj(n);
    node *odd = new node(), *even = new node();
    rep(i, 1, n - 1) {
        int u, v, w;
        cin >> u >> v >> w;
        u--, v--;
        adj[u].pb({v, w});
        adj[v].pb({u, w});
    }
    function<void(int, int, int, int)> dfs = [&](int u, int p, int c, int h) {
        a[u] = c, d[u] = h;
        if (d[u]) ins(odd, a[u]);
        else ins(even, a[u]);
        for (auto i : adj[u]) {
            if (i[0] != p) dfs(i[0], u, c ^ i[1], 1 - h);
        }
    };
    function<int(node*, int)> foo = [&](node * head, int t) {
        node *cur = head;
        if (!cur->ct) return 0;
        int ret = t;
        irep(i, 30, 0) {
            int j = 1;
            if ((1 << i) & ret) j = 0;
            if (!cur->nxt[j] || !cur->nxt[j]->ct) j = 1 - j;
            if (j) ret ^= 1 << i;
            cur = cur->nxt[j];
        }
        return ret;
    };
    function<int(int, int)> getMax = [&](int u, int y) {
        int v = a[u] ^ y;
        if (d[u]) v ^= val, rem(odd, a[u]);
        else rem(even, a[u]);
        int ret = max(foo(odd, v ^ val), foo(even, v));
        if (d[u]) ins(odd, a[u]);
        else ins(even, a[u]);
        return ret;
    };
    dfs(0, 0, 0, 1);
    while (m--) {
        int x, y;
        char ch;
        cin >> ch;
        if (ch == '^') {
            cin >> x;
            val ^= x;
        }
        else {
            cin >> x >> y;
            cout << getMax(x - 1, y) << " ";
        }
    }
    del(odd), del(even);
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
