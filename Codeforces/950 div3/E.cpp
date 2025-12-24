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
    int n, m;
    cin >> n >> m;
    vvi a(n, vi(m)), b(n, vi(m)), at(m, vi(n)), bt(m, vi(n));
    for (auto &i : a) for (auto &j : i) cin >> j;
    for (auto &i : b) for (auto &j : i) cin >> j;
    rep(i, 0, n - 1) {
        rep(j, 0, m - 1) {
            at[j][i] = a[i][j];
            bt[j][i] = b[i][j];
        }
    }
    auto foo = [&]() {
        vi ai(n), bi(n);
        rep(i, 0, n - 1) ai[i] = bi[i] = i;
        rep(i, 0, n - 1) {
            sort(a[i].begin(), a[i].end());
            sort(b[i].begin(), b[i].end());
        }
        sort(ai.begin(), ai.end(), [&](const int& x, const int& y) {
            return a[x][0] < a[y][0];
        });
        sort(bi.begin(), bi.end(), [&](const int& x, const int& y) {
            return b[x][0] < b[y][0];
        });
        rep(i, 0, n - 1) {
            int x = ai[i], y = bi[i];
            rep(j, 0, m - 1) {
                if (a[x][j] != b[y][j]) {
                    return 0;
                }
            }
        }
        return 1;
    };
    if (!foo()) {
        cout << "NO";
        return;
    }
    swap(a, at);
    swap(b, bt);
    swap(n, m);
    if (!foo()) {
        cout << "NO";
        return;
    }
    cout << "YES";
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
