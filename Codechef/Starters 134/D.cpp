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
ll exppow(ll X, ll Y, ll _M = M) { ll R = 1; X %= _M; while (Y > 0) { if (Y % 2) { R = (R * X) % _M; } X = (X * X) % _M, Y /= 2; } return R; }
ll fracmod(ll X, ll Y, ll _M = M) { ll Z = gcd(X, Y); X /= Z; Y /= Z; return (X * exppow(Y, _M - 2, _M)) % _M; }
int random(int l, int r) {
    mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());
    return uniform_int_distribution<int>(l, r)(rng);
}

//---------------------------------------------//

class stringHash {
private:
    int n;
    string s;
    ll p1, p2, M1, M2;
    vl pp1, pp2, fact1, fact2;
public:
    void build() {
        rep(i, 1, n) {
            fact1[i] = (fact1[i - 1] * p1) % M1;
            fact2[i] = (fact2[i - 1] * p2) % M2;
            pp1[i] = (pp1[i - 1] + ((s[i - 1] + 149) * fact1[i]) % M1) % M1;
            pp2[i] = (pp2[i - 1] + ((s[i - 1] + 197) * fact2[i]) % M2) % M2;
        }
    }
    stringHash() {}
    stringHash(string S): n(S.size()), s(S) {
        p1 = 367, p2 = 449, M1 = 1000002161, M2 = 1000002803;
        pp1.assign(n + 5, 0);
        pp2.assign(n + 5, 0);
        fact1.assign(n + 5, 1);
        fact2.assign(n + 5, 1);
        build();
    }
    pl getHash(int l, int r) {
        ll x = (pp1[r] - pp1[l - 1] + M1) % M1, y = (pp2[r] - pp2[l - 1] + M2) % M2;
        return {(x * fact1[n - l]) % M1, (y * fact2[n - l]) % M2};
    }
};

void solve() {
    int n;
    ll ans = 0;
    string s;
    cin >> n >> s;
    stringHash hs(s);
    s = "#" + s;
    map<pl, int> ct;
    vi a(n + 1, -1);
    int cur = 0, prv = 0;
    rep(i, 1, n) {
        if (i > 1 && s[i - 1] == '(' && s[i] == ')') ans += prv, prv++;
        if (i < n && s[i] == s[i + 1] && s[i] == '(') a[cur] = i;
        cur += (s[i] == '(' ? 1 : -1);
        if (i > 1 && s[i - 1] == s[i] && s[i] == ')' && a[cur] != -1) {
            pl hval = hs.getHash(a[cur], i);
            ans += ct[hval];
            ct[hval]++;
            a[cur] = -1;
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
