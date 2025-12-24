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
    int n;
    string s;
    cin >> n >> s;
    int x = 0, y = 0, z = 0, w = 0;
    for (auto &i : s) {
        if (i == 'N') x++;
        if (i == 'S') y++;
        if (i == 'E') z++;
        if (i == 'W') w++;
    }
    if ((x == 1 && y == 1 && !z && !w) || (z == 1 && w == 1 && !x && !y) || abs(x - y) % 2 || (abs(z - w) % 2)) {
        cout << "NO";
        return;
    }
    string ans(n, '.');
    if (x && x == y) {
        bool p = 0, q = 0;
        rep(i, 0, n - 1) {
            if (s[i] == 'N') {
                if (!p) ans[i] = 'R', p = 1;
                else ans[i] = 'H';
            }
            if (s[i] == 'S') {
                if (!q) ans[i] = 'R', q = 1;
                else ans[i] = 'H';
            }
        }
    }
    else if (x || y) {
        int t = abs(x - y) / 2;
        rep(i, 0, n - 1) {
            if (s[i] == 'N') {
                if (x > y && t) ans[i] = 'R', t--;
                else ans[i] = 'H';
            }
            if (s[i] == 'S') {
                if (y > x && t) ans[i] = 'R', t--;
                else ans[i] = 'H';
            }
        }
    }
    if (z && z == w) {
        bool p = 0, q = 0;
        rep(i, 0, n - 1) {
            if (s[i] == 'E') {
                if (!p) ans[i] = 'H', p = 1;
                else ans[i] = 'R';
            }
            if (s[i] == 'W') {
                if (!q) ans[i] = 'H', q = 1;
                else ans[i] = 'R';
            }
        }
    }
    else if (z || w) {
        int t = abs(z - w) / 2;
        rep(i, 0, n - 1) {
            if (s[i] == 'E') {
                if (z > w && t) ans[i] = 'H', t--;
                else ans[i] = 'R';
            }
            if (s[i] == 'W') {
                if (w > z && t) ans[i] = 'H', t--;
                else ans[i] = 'R';
            }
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
    cin >> tt;
    for (int TT = 1; TT <= tt; TT++) { solve(); cout << " \n"[TT != tt]; }
}
