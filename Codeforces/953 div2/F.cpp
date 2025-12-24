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

struct DisjSet {
    int n;
    vi p, r;
    DisjSet() {};
    DisjSet(int N) {
        n = N;
        p.resize(n), r.assign(n, 0);
        rep(i, 0, n - 1) p[i] = i;
    }
    int find(int u) {
        if (p[u] != u) p[u] = find(p[u]);
        return p[u];
    }
    bool merge(int u, int v) {
        int x = find(u), y = find(v);
        if (x == y) return 0;
        if (r[x] > r[y]) p[y] = x;
        else if (r[y] > r[x]) p[x] = y;
        else p[x] = y, r[y]++;
        return 1;
    }
};

int spf[1000005];

void solve() {
    int n, k, oc = 0;
    cin >> n >> k;
    vi a(n);
    for (auto &i : a) cin >> i;
    rep(i, 0, n - 1) a.pb(a[i]);
    ll ans = 0;
    rep(i, 0, n - 1) if (a[i] == 1) ans += n;
    n = a.size();
    map<int, vi> p;
    rep(i, 1, a.size() - 1) {
        int y = a[i];
        while (y > 1) {
            int x = spf[y];
            p[x].pb(i);
            while (y % x == 0) y /= x;
        }
    }
    DisjSet dsu(a.size());
    for (auto &itr : p) {
        vi t = itr.second;
        rep(i, 1, t.size() - 1) if (t[i] - t[i - 1] <= k) dsu.merge(t[i], t[i - 1]);
    }
    set<int> arr;
    rep(i, 1, a.size() - 1) if (a[i] != 1) arr.insert(dsu.find(i));
    cout << ans + arr.size();
}

int main() {
    cin.sync_with_stdio(false);
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

#ifndef ONLINE_JUDGE
    freopen("input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);
#endif

    memset(spf, -1, sizeof spf);
    spf[1] = 1;
    for (int i = 2; i <= 1000000; i++) {
        if (spf[i] == -1) {
            for (int j = i; j <= 1000000; j += i) {
                if (spf[j] == -1) spf[j] = i;
            }
        }
    }

    int tt = 1;
    cin >> tt;
    for (int TT = 1; TT <= tt; TT++) { solve(); cout << " \n"[TT != tt]; }
}
