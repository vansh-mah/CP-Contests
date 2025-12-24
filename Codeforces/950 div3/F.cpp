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

/*
. x . . .
. x . . .
. . . x .
. . x . .
. . . . .
*/

void solve() {
    ll n, m, k, r, c, v, mn, prv;
    cin >> n >> m >> k;
    vvl a(k, vl(3));
    vl ans(k);
    rep(i, 0, k - 1) {
        cin >> a[i][0] >> a[i][1];
        a[i][2] = i;
    }
    sort(a.begin(), a.end(), [&](const vl & x, const vl & y) {
        if (x[1] == y[1]) return x[0] < y[0];
        return x[1] < y[1];
    });
    r = 0, c = 1, v = 0;
    vvl b;
    rep(i, 0, k - 1) {
        if (a[i][0] <= r) continue;
        b.pb(a[i]);
        v += (a[i][0] - r) * (a[i][1] - 1);
        r = a[i][0], c = a[i][1];
    }
    v += (n - r) * m;
    swap(a, b);
    k = a.size();
    sort(a.begin(), a.end());
    rep(i, 0, k - 1) {
        if (i == k - 1 || (i < k - 1 && a[i][1] != a[i + 1][1])) {
            ll x = a[i][0] - (i ? a[i - 1][0] : 0);
            ans[a[i][2]] = x * ((i == k - 1 ? m : a[i + 1][1] - 1) - a[i][1] + 1);
        }
    }
    cout << v << "\n";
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
