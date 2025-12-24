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

int msb(int x) {
    irep(i, 25, 0) if ((1 << i) & x) return i + 1;
    return 0;
}

void solve() {
    int n;
    cin >> n;
    vi a(n), ans(n + 1, -1);
    for (auto &i : a) cin >> i;
    int mex = 0, op = 0, f = 1;
    rep(i, 0, n - 1) {
        ans[i] = op + a[i];
        if (!a[i]) {
            if (!i) {
                f = 0;
                break;
            }
            int v = -1, j;
            if (a[0] > 1) v = 0;
            irep(k, 25, 0) {
                if ((1 << k) & i) {
                    j = k;
                    break;
                }
            }
            int t = 0;
            irep(k, j, 0) {
                t *= 2;
                if ((1 << k) & i) t++;
                if (a[t] > 1) v = t;
            }
            if (v == -1) {
                f = 0;
                break;
            }
            a[v]--;
            op += msb(i) - msb(v);
        }
    }
    if (f) ans[n] = op;
    for (auto &i : ans) cout << i << " ";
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
