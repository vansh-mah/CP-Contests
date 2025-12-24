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

void solve() {
    ll n, k;
    cin >> n >> k;
    vl a(n);
    for (auto &i : a) cin >> i;
    map<ll, vi> arr;
    rep(i, 0, n - 1) arr[a[i] % k].pb(i);
    ll ans = 0, oc = 0;
    for (auto &itr : arr) {
        vi& t = itr.second;
        int m = t.size();
        if (m % 2) oc++;
        if (oc > 1) {
            cout << -1;
            return;
        }
        sort(t.begin(), t.end(), [&](const int& x, const int& y) {
            return a[x] < a[y];
        });
        if (m % 2) {
            vl pref(m + 5), suf(m + 5);
            rep(i, 2, m) pref[i] = pref[i - 2] + (a[t[i - 1]] - a[t[i - 2]]) / k;
            ll val = pref[m - 1];
            irep(i, m - 1, 1) {
                suf[i] = suf[i + 2] + (a[t[i]] - a[t[i - 1]]) / k;
                if ((i - 1) % 2) {
                    val = min(val, pref[i - 2] + suf[i + 2] + (a[t[i]] - a[t[i - 2]]) / k);
                }
                else val = min(val, pref[i - 1] + suf[i + 1]);
            }
            ans += val;
        }
        else {
            rep(i, 1, m - 1) {
                ans += (a[t[i]] - a[t[i - 1]]) / k;
                i++;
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
