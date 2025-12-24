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

const int MAXN = 500005;
string s;
int n, m, gap;
int sa[MAXN], pos[MAXN], tmp[MAXN];

bool sufCmp(int i, int j) {
    if (pos[i] != pos[j]) return pos[i] < pos[j];
    i += gap, j += gap;
    return (i < n && j < n) ? pos[i] < pos[j] : i > j;
}

void buildSA() {
    rep(i, 0, n - 1) sa[i] = i, pos[i] = s[i];
    for (gap = 1;; gap *= 2) {
        sort(sa, sa + n, sufCmp);
        rep(i, 0, n - 1) tmp[i + 1] = tmp[i] + sufCmp(sa[i], sa[i + 1]);
        rep(i, 0, n - 1) pos[sa[i]] = tmp[i];
        if (tmp[n - 1] == n - 1) break;
    }
}

void solve() {
    cin >> s >> m;
    n = s.size();
    buildSA();
    while (m--) {
        string t;
        cin >> t;
        int l = 0, r = n - 1, mid, x = -1, y;
        while (l <= r) {
            mid = (l + r) / 2;
            int j = sa[mid], f = 0;
            rep(k, 0, t.size() - 1) {
                if (s[j + k] < t[k]) {
                    f = -1;
                    break;
                }
                if (s[j + k] > t[k]) {
                    f = 1;
                    break;
                }
            }
            if (f == -1) l = mid + 1;
            else if (f == 1) r = mid - 1;
            else if (n - j < t.size()) l = mid + 1;
            else x = mid, r = mid - 1;
        }
        if (x == -1) {
            cout << 0 << "\n";
            continue;
        }
        l = 0, r = n - 1;
        while (l <= r) {
            mid = (l + r) / 2;
            int j = sa[mid], f = 0;
            rep(k, 0, t.size() - 1) {
                if (s[j + k] < t[k]) {
                    f = -1;
                    break;
                }
                if (s[j + k] > t[k]) {
                    f = 1;
                    break;
                }
            }
            if (f == -1) l = mid + 1;
            else if (f == 1) r = mid - 1;
            else if (n - j < t.size()) l = mid + 1;
            else y = mid, l = mid + 1;
        }
        cout << y - x + 1 << "\n";
    }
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
    for (int TT = 1; TT <= tt; TT++) { solve(); cout << " \n"[TT != tt]; }
}
