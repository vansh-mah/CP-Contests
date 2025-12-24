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

//---------------------------------------------//

void solve() {
    int n, m, k;
    cin >> n >> m >> k;
    vector<string> a(n);
    vvi t(k, vi(3)), ct(k, vi(13));
    for (auto &i : a) { cin >> i; }
    rep(i, 0, k - 1) {
        cin >> t[i][0] >> t[i][1] >> t[i][2];
        t[i][0]--, t[i][1]--;
        rep(v, 1, 12) {
            ct[i][v] = 0;
            rep(x, 0, n - 1) {
                rep(y, 0, m - 1) {
                    if (a[x][y] == '#' && (x - t[i][0]) * (x - t[i][0]) + (y - t[i][1]) * (y - t[i][1]) <= v * v) { ct[i][v]++; }
                }
            }
        }
    }
    vl dp(1 << 13, 0);
    rep(i, 0, k - 1) {
        irep(j, (1 << 13) - 1, 0) {
            rep(v, 1, 12) {
                if (((1 << v) & j) == 0) {
                    dp[j | (1 << v)] = max(dp[j | (1 << v)], dp[j] + ct[i][v] * t[i][2]);
                }
            }
        }
    }
    ll ans = 0;
    ll pp[13];
    pp[0] = 1;
    rep(i, 1, 12) { pp[i] = pp[i - 1] * 3; }
    rep(i, 0, (1 << 13) - 1) {
        rep(j, 1, 12) {
            if ((1 << j) & i) {
                dp[i] -= pp[j];
            }
        }
        ans = max(ans, dp[i]);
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
