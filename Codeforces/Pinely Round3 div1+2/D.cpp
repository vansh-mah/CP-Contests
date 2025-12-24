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
ll M = 998244353;

//---------------------------------------------//
ll gcd(ll XX, ll YY) { return YY == 0 ? XX : gcd(YY, XX % YY);}
ll lcm(ll XX, ll YY) { return XX * YY / gcd(XX, YY); }
ll exppow(ll XX, ll YY, ll MM = M) {
    XX %= MM;
    ll ret = 1;
    while (YY > 0) {
        if (YY % 2) {
            ret = (ret * XX) % MM;
        }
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

void solve() {
    int n;
    ll k, v, t = -1;
    cin >> n >> k;
    vl a(n);
    rep(i, 0, n - 1) {
        cin >> a[i];
        if (a[i] == k) {
            t = a[i];
        }
        else if (!i) {
            v = abs(a[i] - k);
        }
        else {
            v = gcd(v, abs(a[i] - k));
        }
    }
    if (t != -1) {
        sort(a.begin(), a.end());
        if (a[0] == a.back()) {
            cout << 0;
        }
        else {
            cout << -1;
        }
        return;
    }
    ll ret = 0;
    map<ll, int> arr;
    for (auto &x : a) {
        arr[k + (x - k) / (abs(x - k) / v)]++;
        ret += abs(x - k) / v - 1;
    }
    if (arr.begin()->second == n && arr.begin()->first > 0) {
        cout << ret;
    }
    else {
        cout << -1;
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
    cin >> tt;
    for (int TT = 1; TT <= tt; TT++) {
        solve();
        cout << "\n";
    }
}
