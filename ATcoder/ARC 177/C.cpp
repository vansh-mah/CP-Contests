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

char a[505][505];

void solve() {
    int n;
    cin >> n;
    rep(i, 1, n) rep(j, 1, n) cin >> a[i][j];
    int ans = 0;
    auto foo = [&](int sx, int sy, int tx, int ty, char c) {
        vvi dp(n + 1, vi(n + 1, 1e9));
        priority_queue<vi, vvi, greater<vi>> pq;
        dp[sx][sy] = 0;
        pq.push({0, sx, sy});
        while (pq.size()) {
            int cost = pq.top()[0], x = pq.top()[1], y = pq.top()[2];
            pq.pop();
            if (dp[x][y] != cost) continue;
            if (x > 1 && dp[x - 1][y] > cost + (a[x - 1][y] != c)) {
                dp[x - 1][y] = cost + (a[x - 1][y] != c);
                pq.push({dp[x - 1][y], x - 1, y});
            }
            if (y > 1 && dp[x][y - 1] > cost + (a[x][y - 1] != c)) {
                dp[x][y - 1] = cost + (a[x][y - 1] != c);
                pq.push({dp[x][y - 1], x, y - 1});
            }
            if (x < n && dp[x + 1][y] > cost + (a[x + 1][y] != c)) {
                dp[x + 1][y] = cost + (a[x + 1][y] != c);
                pq.push({dp[x + 1][y], x + 1, y});
            }
            if (y < n && dp[x][y + 1] > cost + (a[x][y + 1] != c)) {
                dp[x][y + 1] = cost + (a[x][y + 1] != c);
                pq.push({dp[x][y + 1], x, y + 1});
            }
        }
        return dp[tx][ty];
    };
    cout << foo(1, 1, n, n, a[1][1]) + foo(1, n, n, 1, a[1][n]);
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
