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

vector<int> z_function(string s) {
    int n = s.size();
    vector<int> z(n);
    int l = 0, r = 0;
    for (int i = 1; i < n; i++) {
        if (i < r) {
            z[i] = min(r - i, z[i - l]);
        }
        while (i + z[i] < n && s[z[i]] == s[i + z[i]]) {
            z[i]++;
        }
        if (i + z[i] > r) {
            l = i;
            r = i + z[i];
        }
    }
    return z;
}

void solve() {
    string s;
    cin >> s;
    int n = s.size();
    int ind = -1;
    rep(i, 0, n - 1) {
        if (s[i] != 'a') {
            ind = i;
            break;
        }
    }
    if (ind == -1) {
        cout << n - 1;
        return;
    }
    string t = s.substr(ind, n - ind);
    vi z = z_function(t);
    vi last(n, -1);
    vvi count(n + 1);
    rep(i, 0, n - 1) {
        if (s[i] == s[ind]) count[z[i - ind]].pb(i);
        if (i) {
            if (s[i - 1] == 'a') last[i] = last[i - 1];
            else last[i] = i - 1;
        }
    }
    ll ans = 0;
    set<int> pos;
    irep(l, n, 1) {
        for (auto &i : count[l]) pos.insert(i);
        if (ind + l - 1 >= n || s[ind + l - 1] == 'a') continue;
        // cout << l << ": ";
        int i = ind, j = ind + l - 1, left = ind, right, mid = 1e9;
        while (1) {
            // cout << "[ " << i << " " << j << " ] ";
            auto itr = pos.upper_bound(j);
            if (itr == pos.end()) {
                if (j < n - 1 &&
                        (s[n - 1] != 'a' || last[n - 1] > j)) left = -1;
                else right = n - j - 1;
                break;
            }
            int x = *itr;
            if (last[x] > j) {
                left = -1;
                break;
            }
            mid = min(mid, x - j - 1);
            i = x, j = x + l - 1;
        }
        if (left == -1) continue;
        // cout << " : " << left << " " << mid << " " << right << "\n";
        else rep(k, 0, min(left, mid)) ans += min(mid - k, right) + 1;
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
