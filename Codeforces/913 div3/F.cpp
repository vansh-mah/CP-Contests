#include <bits/stdc++.h>

#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace __gnu_pbds;
#define ordered_set tree<int, null_type,less<int>, rb_tree_tag,tree_order_statistics_node_update>

using namespace std;
#define ll long long
#define ull unsigned long long
#define INF 1e9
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
ll M = 1e9 + 7;

//---------------------------------------------//
ll gcd(ll XX, ll YY) { return YY == 0 ? XX : gcd(YY, XX % YY);}
ll exppow(ll XX, ll YY, ll MM = M) {
    XX %= MM;
    ll ret = 1;
    while (YY > 0) {
        if (YY % 2)
            ret = (ret * XX) % MM;
        XX = (XX * XX) % MM;
        YY /= 2;
    }
    return ret;
}
ll fracmod(ll XX, ll YY, ll MM = M) {
    ll ZZ = gcd(XX, YY);
    XX = XX / ZZ;
    YY = YY / ZZ;
    return (XX * exppow(YY, MM - 2, MM)) % MM;
}

void modmul(int &XX, int YY, int MM = M) { XX = (XX * YY) % MM; }
void modadd(int &XX, int YY, int MM = M) { XX = (((XX + YY) % MM) + MM) % MM;}
void modmul(ll &XX, ll YY, ll MM = M) { XX = (XX * YY) % MM; }
void modadd(ll &XX, ll YY, ll MM = M) { XX = (((XX + YY) % MM) + MM) % MM;}

//---------------------------------------------//

int n;
vi a, s;

bool isSorted(vi b) {
    rep(i, 0, n - 1) {
        if (b[i] != s[i]) {
            return 0;
        }
    }
    return 1;
}

int foo() {
    int ret = INF;
    rep(i, 0, n) {
        int ct = 1, j = i;
        while (ct < n && a[j % n] <= a[(j + 1) % n]) {
            j++;
            ct++;
        }
        if (ct == n) {
            ret = min(ret, min(n - i, i + 2));
        }
        i = j;
    }
    irep(i, n - 1, 0) {
        int ct = 1, j = i;
        while (ct < n && a[(j % n + n) % n] <= (a[((j - 1) % n + n) % n])) {
            j--;
            ct++;
        }
        if (ct == n) {
            ret = min(ret, min(n - i, i + 2));
        }
        i = j;
    }
    return ret;
}

void solve() {
    a.clear();
    s.clear();
    cin >> n;
    a.resize(n);
    for (auto &x : a) {
        cin >> x;
        s.pb(x);
    }

    sort(s.begin(), s.end());
    if (isSorted(a)) {
        cout << 0;
        return;
    }
    reverse(a.begin(), a.end());
    if (isSorted(a)) {
        cout << 1;
        return;
    }
    int ans = foo() + 1;
    reverse(a.begin(), a.end());
    ans = min(ans, foo());
    cout << (ans == INF ? -1 : ans);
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
    for (int TT = 1; TT <= tt; TT++) {
        solve();
        cout << "\n";
    }
}
