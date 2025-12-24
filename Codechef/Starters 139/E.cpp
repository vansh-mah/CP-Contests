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

ll pp[2005][2005], ncr[2005][2005];

int n, b, k;
vi a;

ll foo(vi A) {
    swap(A, a);
    ordered_set d;
    ll ret = 0;
    rep(i, 0, n - 1) {
        if (!i && !a[i]) continue;
        cout << ret << " ";
        // less than max
        if (a[i]) {
            if (!i || (i == 1 && !a[i - 1])) {
                // first cant be zero
                ret += (pp[k][n - i - 1] * ((a[i] - 1) * ncr[b - 1][k - 1]) % M) % M;
            }
            else {
                ll v = d.order_of_key(a[i]), x;
                if (d.size() == k) {
                    ret += (pp[k][n - i - 1] * v) % M;
                }
                else {
                    // use current from existing
                    x = (v * ncr[b - d.size()][k - d.size()]) % M;
                    ret += (pp[k][n - i - 1] * x) % M;
                    // use current from new
                    v = d.order_of_key(a[i] + 1);
                    x = ((a[i] - v) * ncr[b - d.size() - 1][k - d.size() - 1]) % M;
                    ret += (pp[k][n - i - 1] * x) % M;
                }
            }
        }
        d.insert(a[i]);
        ret %= M;
        if (d.size() > k) break;
        if (i == n - 1) ret++;
    }
    cout << ret << "\n";
    return ret % M;
}

void solve() {
    cin >> n >> b >> k;
    vi l(n), r(n);
    for (auto &i : l) cin >> i;
    for (auto &i : r) cin >> i;
    irep(i, n - 1, 0) {
        if (l[i]) {
            l[i]--;
            while (++i < n) l[i] = b - 1;
            break;
        }
    }
    for (auto &i : l) cout << i << " ";
    cout << "\n";
    for (auto &i : r) cout << i << " ";
    cout << "\n";
    ll y = foo(l), x = foo(r);
    cout << y << " " << x << ": ";
    cout << (x - y + M) % M;
}

int main() {
    cin.sync_with_stdio(false);
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

#ifndef ONLINE_JUDGE
    freopen("input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);
#endif

    rep(i, 1, 2000) {
        pp[i][0] = 1;
        rep(j, 1, 2000) pp[i][j] = (pp[i][j - 1] * i) % M;
    }
    memset(ncr, 0, sizeof ncr);
    rep(i, 0, 2000) {
        rep(j, 0, i) {
            if (!j || j == i) ncr[i][j] = 1;
            else ncr[i][j] = (ncr[i - 1][j - 1] + ncr[i - 1][j]) % M;
        }
    }

    int tt = 1;
    cin >> tt;
    for (int TT = 1; TT <= tt; TT++) { solve(); cout << " \n"[TT != tt]; }
}
