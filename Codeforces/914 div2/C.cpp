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

void solve() {
    int n, k;
    cin >> n >> k;
    vl a(n);
    for (auto &x : a) {
        cin >> x;
    }
    sort(a.begin(), a.end());
    ll ans = a[0];
    if (k > 2) {
        ans = 0;
    }
    else {
        rep(i, 0, n - 2) {
            ans = min(ans, a[i + 1] - a[i]);
        }
        if (k == 2) {
            rep(i, 0, n - 2) {
                rep(j, i + 1, n - 1) {
                    ll t = a[j] - a[i];
                    int l = 0, r = n - 1, mid, v = -1;
                    while (l <= r) {
                        mid = (l + r) / 2;
                        if (a[mid] <= t) {
                            v = mid;
                            l = mid + 1;
                        }
                        else {
                            r = mid - 1;
                        }
                    }
                    if (v != -1) {
                        ans = min(ans, t - a[v]);
                    }
                    l = 0, r = n - 1, v = -1;
                    while (l <= r) {
                        mid = (l + r) / 2;
                        if (a[mid] >= t) {
                            v = mid;
                            r = mid - 1;
                        }
                        else {
                            l = mid + 1;
                        }
                    }
                    if (v != -1) {
                        ans = min(ans, a[v] - t);
                    }
                }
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
    for (int TT = 1; TT <= tt; TT++) {
        solve();
        cout << "\n";
    }
}
