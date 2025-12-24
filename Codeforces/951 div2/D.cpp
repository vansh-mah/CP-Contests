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

ll pp1[100005], pp2[100005], h1[100005], h2[100005], hr1[100005], hr2[100005];
ll p1 = 131, p2 = 83, M1 = 1000001531, M2 = 1000001677;

void calc() {
    pp1[0] = pp2[0] = 1;
    rep(i, 1, 100000) {
        pp1[i] = (pp1[i - 1] * p1) % M1;
        pp2[i] = (pp2[i - 1] * p2) % M2;
    }
}

bool cmp(ll a, ll b, ll c, ll d, ll e, ll f) {
    return (a == c && b == d) || (a == e && b == f);
}

void solve() {
    int n, k;
    string s;
    cin >> n >> k >> s;
    ll a1 = 0, a2 = 0, b1 = 0, b2 = 0;
    char p = '0', q = '1';
    rep(i, 1, n) {
        a1 = (a1 + 1ll * (p + 5) * pp1[i]) % M1;
        a2 = (a2 + 1ll * (p + 7) * pp2[i]) % M2;
        b1 = (b1 + 1ll * (q + 5) * pp1[i]) % M1;
        b2 = (b2 + 1ll * (q + 7) * pp2[i]) % M2;
        if (i % k == 0) swap(p, q);
    }
    h1[0] = h2[0] = hr1[n + 1] = hr2[n + 1] = 0;
    rep(i, 1, n) {
        h1[i] = (h1[i - 1] + 1ll * (s[i - 1] + 5) * pp1[i]) % M1;
        h2[i] = (h2[i - 1] + 1ll * (s[i - 1] + 7) * pp2[i]) % M2;
    }
    irep(i, n, 1) {
        hr1[i] = (hr1[i + 1] + 1ll * (s[i - 1] + 5) * pp1[n - i + 1]) % M1;
        hr2[i] = (hr2[i + 1] + 1ll * (s[i - 1] + 7) * pp2[n - i + 1]) % M2;
    }
    rep(i, 1, n) {
        ll t1 = (h1[i] + hr1[i + 1] * pp1[i]) % M1;
        ll t2 = (h2[i] + hr2[i + 1] * pp2[i]) % M2;
        if (cmp(t1, t2, a1, a2, b1, b2)) {
            cout << i;
            return;
        }
    }
    cout << -1;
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
