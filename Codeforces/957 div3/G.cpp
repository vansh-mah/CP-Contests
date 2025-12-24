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

const int N = 100000;
ll factInv[N + 1], natInv[N + 1], fact[N + 1];

void calc() {
    fact[0] = fact[1] = natInv[0] = natInv[1] = factInv[0] = factInv[1] = 1;
    rep(i, 2, N) {
        natInv[i] = (natInv[M % i] * (M - M / i)) % M;
        factInv[i] = (natInv[i] * factInv[i - 1]) % M;
        fact[i] = (fact[i - 1] * i) % M;
    }
}

ll ncr(int n, int r) {
    if (n < r || n < 0 || r < 0) return 0;
    return (fact[n] * ((factInv[r] * factInv[n - r]) % M)) % M;
}

/*
1 2 3 -> 7
1 2 4 -> 7
1 2 5 -> 7

*/

void solve() {
    int n;
    cin >> n;
    ll ans = 1;
    rep(i, 1, n) {
        rep(j, i + 1, 2 * i + 1) {
            int l = j - i - 1, r = max(0, i - l);
            int lo = min(n, j - 1), ro = max(0, n - j);
            if (l < 0 || l > n || l > lo || r > ro) continue;
            ans = (ans + ((ncr(lo, l) * ncr(ro, r)) % M) * j) % M;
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

    calc();

    int tt = 1;
    cin >> tt;
    for (int TT = 1; TT <= tt; TT++) { solve(); cout << " \n"[TT != tt]; }
}
