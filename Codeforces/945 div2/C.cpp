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

vi foo(vi a, int s) {
    int n = a.size(), ret = 0;
    vpi b, c;
    rep(i, 0, n - 1) {
        if (i >= s && (s - i) % 2 == 0) b.pb({a[i], i});
        else c.pb({a[i], i});
    }
    sort(b.begin(), b.end());
    sort(c.begin(), c.end());
    rep(i, 0, b.size() - 1) a[b[i].second] += n - i;
    irep(i, c.size() - 1, 0) a[c[i].second] += c.size() - i;
    return a;
}

int poo(vi a) {
    int ret = 0;
    rep(i, 1, a.size() - 2) ret += a[i] > a[i - 1] && a[i] > a[i + 1];
    return ret;
}

void solve() {
    int n;
    cin >> n;
    vi a(n), b;
    for (auto &i : a) cin >> i;
    vi p = foo(a, 1), q = foo(a, 2);
    if (poo(p) < poo(q)) swap(p, q);
    assert(poo(p) == n / 2 - 1);
    rep(i, 0, n - 1) cout << p[i] - a[i] << " ";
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
