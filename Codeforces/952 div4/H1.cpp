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
        p.resize(n), r.resize(n);
        rep(i, 0, n - 1) p[i] = i, r[i] = 1;
    }
    int find(int u) {
        if (p[u] != u) p[u] = find(p[u]);
        return p[u];
    }
    bool merge(int u, int v) {
        int x = find(u), y = find(v);
        if (x == y) return 0;
        if (r[x] > r[y]) p[y] = x, r[x] += r[y];
        else p[x] = y, r[y] += r[x];
        return 1;
    }
};

int t[4][2] = {{ -1, 0}, {1, 0}, {0, -1}, {0, 1}};

void solve() {
    int n, m;
    cin >> n >> m;
    vector<string> a(n);
    for (auto &i : a) cin >> i;
    DisjSet dsu(n * m);
    auto merge = [&](int x, int y, int z, int w) {
        if (x >= 0 && x < n && y >= 0 && y < m &&
                z >= 0 && z < n && w >= 0 && w < m &&
                a[x][y] == '#' && a[z][w] == '#') dsu.merge(x * m + y, z * m + w);
    };
    rep(i, 0, n - 1) {
        rep(j, 0, m - 1) {
            rep(k, 0, 3) merge(i, j, i + t[k][0], j + t[k][1]);
        }
    }
    int ans = 0;
    rep(i, 0, n - 1) {
        set<int> p;
        int s = 0, rem = 0;
        rep(j, 0, m - 1) {
            if (a[i][j] == '#' && !p.count(dsu.find(i * m + j))) {
                p.insert(dsu.find(i * m + j));
                s += dsu.r[dsu.find(i * m + j)];
            }
            else if (a[i][j] != '#') {
                rem++;
                rep(k, 0, 3) {
                    int nx = i + t[k][0], ny = j + t[k][1];
                    if (nx >= 0 && ny >= 0 && nx < n && ny < m && a[nx][ny] == '#') {
                        if (!p.count(dsu.find(nx * m + ny))) {
                            p.insert(dsu.find(nx * m + ny));
                            s += dsu.r[dsu.find(nx * m + ny)];
                        }
                    }
                }
            }
        }
        ans = max(ans, s + rem);
    }
    rep(j, 0, m - 1) {
        set<int> p;
        int s = 0, rem = 0;
        rep(i, 0, n - 1) {
            if (a[i][j] == '#' && !p.count(dsu.find(i * m + j))) {
                p.insert(dsu.find(i * m + j));
                s += dsu.r[dsu.find(i * m + j)];
            }
            else if (a[i][j] != '#') {
                rem++;
                rep(k, 0, 3) {
                    int nx = i + t[k][0], ny = j + t[k][1];
                    if (nx >= 0 && ny >= 0 && nx < n && ny < m && a[nx][ny] == '#') {
                        if (!p.count(dsu.find(nx * m + ny))) {
                            p.insert(dsu.find(nx * m + ny));
                            s += dsu.r[dsu.find(nx * m + ny)];
                        }
                    }
                }
            }
        }
        ans = max(ans, s + rem);
    }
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
    for (int TT = 1; TT <= tt; TT++) { solve(); cout << " \n"[TT != tt]; }
}
