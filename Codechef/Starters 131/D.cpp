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

const int N = 10000000;

int spf[N + 5];

vi getD(int x) {
    vi a, ret;
    while (x) {
        a.pb(x % 10);
        x /= 10;
    }
    sort(a.begin(), a.end());
    do {
        if (!a[0]) continue;
        ret.pb(0);
        for (auto &i : a) ret.back() = ret.back() * 10 + i;;
    } while (next_permutation(a.begin(), a.end()));
    return ret;
}

void solve() {
    int x, y, ans = 1;
    cin >> x >> y;
    vi a = getD(x), b = getD(y);
    set<int> ma;
    for (auto &i : a) {
        while (i > 1) {
            ma.insert(spf[i]);
            i /= spf[i];
        }
    }
    for (auto &i : b) {
        while (i > 1) {
            if (ma.find(spf[i]) != ma.end()) ans = max(ans, spf[i]);
            i /= spf[i];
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

    memset(spf, -1, sizeof spf);
    spf[1];
    for (int i = 2; i <= N; i++) {
        if (spf[i] == -1) {
            for (int j = i; j <= N; j += i) if (spf[j] == -1) spf[j] = i;
        }
    }

    int tt = 1;
    cin >> tt;
    for (int TT = 1; TT <= tt; TT++) { solve(); cout << " \n"[TT != tt]; }
}
