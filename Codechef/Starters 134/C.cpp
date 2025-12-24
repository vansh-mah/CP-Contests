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

int t[4][2] = {{ -1, 0}, {1, 0}, {0, -1}, {0, 1}};

void solve() {
    int n, m;
    cin >> n >> m;
    vector<string> a(n);
    for (auto &i : a) cin >> i;
    vvi dp(n, vi(m, 1e9));
    priority_queue<vi, vvi, greater<vi>> pq;
    rep(i, 0, n - 1) {
        dp[i][0] = a[i][0] == '1';
        pq.push({dp[i][0], i, 0});
        if (m > 1) {
            dp[i][m - 1] = a[i][m - 1] == '1';
            pq.push({dp[i][m - 1], i, m - 1});
        }
    }
    rep(i, 1, m - 2) {
        dp[0][i] = a[0][i] == '1';
        pq.push({dp[0][i], 0, i});
        if (n > 1) {
            dp[n - 1][i] = a[n - 1][i] == '1';
            pq.push({dp[n - 1][i], n - 1, i});
        }
    }
    while (pq.size()) {
        int c = pq.top()[0], x = pq.top()[1], y = pq.top()[2];
        pq.pop();
        if (dp[x][y] != c) continue;
        rep(i, 0, 3) {
            int nx = x + t[i][0], ny = y + t[i][1];
            if (nx >= 0 && nx < n && ny >= 0 && ny < m) {
                int nc = c + (a[nx][ny] == '1');
                if (dp[nx][ny] > nc) {
                    dp[nx][ny] = nc;
                    pq.push({nc, nx, ny});
                }
            }
        }
    }
    int ans = 0;
    rep(i, 0, n - 1) rep(j, 0, m - 1) if (a[i][j] == '0') ans = max(ans, dp[i][j]);
    // rep(i, 0, n - 1) {
    //     rep(j, 0, m - 1) cout << dp[i][j] << " ";
    //     cout << "\n";
    // }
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
