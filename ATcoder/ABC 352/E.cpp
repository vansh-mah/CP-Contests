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
#define popcount(x) (__builtin_popcountll(x))
ll M = 1000000007;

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

void solve() {
    int n, m;
    cin >> n >> m;
    ll mst = 0;
    vi p(n), r(n);
    rep(i, 0, n - 1) p[i] = i, r[i] = 0;
    function<int(int)> find = [&](int u) -> int {
        if (p[u] != u) p[u] = find(p[u]);
        return p[u];
    };
    auto merge = [&](int u, int v, ll c) {
        int x = find(u), y = find(v);
        if (x == y) return;
        mst += c;
        if (r[x] < r[y]) p[x] = y;
        else if (r[y] < r[x]) p[y] = x;
        else p[y] = x, r[x]++;
    };

    vector<pair<int, vi>> edge(m);
    rep(i, 0, m - 1) {
        int k, c, u;
        cin >> k >> c;
        edge[i] = {c, {}};
        rep(j, 1, k) {
            cin >> u;
            edge[i].second.pb(u - 1);
        }
    }
    sort(edge.begin(), edge.end());
    for (auto &i : edge) {
        vi& t = i.second;
        rep(j, 0, t.size() - 2) merge(t[j], t[j + 1], i.first);
    }
    rep(i, 1, n - 1) if (find(i) != find(i - 1)) mst = -1;
    cout << mst;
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
