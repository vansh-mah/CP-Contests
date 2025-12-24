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

map<string, bool> dp;
int a[3][3], lines[8][3] = {
    {0, 1, 2},
    {3, 4, 5},
    {6, 7, 8},
    {0, 3, 6},
    {1, 4, 7},
    {2, 5, 8},
    {0, 4, 8},
    {2, 4, 6}
};

void solve() {
    rep(i, 0, 2) { rep(j, 0, 2) { cin >> a[i][j]; } }
    auto check = [&](string s) {
        // game over check
        ll one = 0, two = 0;
        rep(i, 0, 8) {
            if (s[i] == '1') { one += a[i / 3][i % 3]; }
            if (s[i] == '2') { two += a[i / 3][i % 3]; }
        }
        int z = 0;
        for (auto &i : s) { z += i == '0'; }
        if (!z) {
            if (one > two) { return 1; }
            else { return 2; }
        }
        // red or blue line check
        rep(i, 0, 7) {
            bool f = 1;
            rep(j, 1, 2) {
                if (s[lines[i][j]] != s[lines[i][0]]) {
                    f = 0;
                    break;
                }
            }
            if (f) { return s[lines[i][0]] - '0'; }
        }
        return 0;
    };
    function<bool(string, int)> dfs = [&](string s, int turn) -> bool{
        if (dp.find(s) != dp.end()) { return dp[s]; }
        int cc = check(s);
        if (cc) {
            if (cc % 2 == turn % 2) { return 1; }
            else { return 0; }
        }
        int nt = turn + 1;
        char ch = turn + '0';
        if (nt > 2) { nt = 1; }
        bool ret = 0;
        rep(i, 0, 8) {
            if (s[i] == '0') {
                swap(s[i], ch);
                ret = ret || !dfs(s, nt);
                swap(s[i], ch);
            }
        }
        dp[s] = ret;
        return ret;
    };
    string T(9, '0');
    if (dfs(T, 1)) { cout << "Takahashi"; }
    else { cout << "Aoki"; }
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
