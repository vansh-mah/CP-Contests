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

int d[4][2] = {{ -1, 0}, {1, 0}, {0, -1}, {0, 1}};

void solve() {
    int n, m, k, x, y;
    cin >> n >> m >> k >> x >> y;
    x--, y--;
    vvi a(n, vi(m));
    for (auto &i : a) for (auto &j : i) cin >> j;
    vvl dp(n, vl(m, -INF));
    dp[x][y] = 0;
    rep(i, 1, min(k, 2 * n * m)) {
        vvl t(n, vl(m));
        rep(i, 0, n - 1) {
            rep(j, 0, m - 1) {
                t[i][j] = dp[i][j] + a[i][j];
                rep(p, 0, 3) {
                    x = i + d[p][0], y = j + d[p][1];
                    if (x >= 0 && y >= 0 && x < n && y < m) {
                        t[i][j] = max(t[i][j], dp[x][y] + a[i][j]);
                    }
                }
            }
        }
        swap(dp, t);
    }
    ll ans = -INF;
    rep(i, 0, n - 1) {
        rep(j, 0, m - 1) {
            dp[i][j] += 1ll * max(0, k - 2 * n * m) * a[i][j];
            ans = max(ans, dp[i][j]);
        }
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
    // cin >> tt;
    for (int TT = 1; TT <= tt; TT++) { solve(); cout << " \n"[TT != tt]; }
}
