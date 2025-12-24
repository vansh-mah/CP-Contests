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

void solve() {
    int n, x, y;
    cin >> n >> x >> y;
    if (x > y) { swap(x, y); }
    vi a(n);
    rep(i, 0, n - 1) { cin >> a[i]; }

    auto foo = [&]() {
        rep(i, 0,  n - 2) {
            if (a[i] > a[i + 1]) { return 0; }
        }
        return 1;
    };

    if (foo()) {
        cout << "YES";
        return;
    }
    rep(i, 0, n - 2) {
        if (a[i] > a[i + 1]) {
            // swap a[i]
            {
                swap(a[i], x);
                if (foo()) {
                    cout << "YES";
                    return;
                }
                if (a[i] > a[i + 1]) {
                    swap(a[i + 1], y);
                    if (foo()) {
                        cout << "YES";
                        return;
                    }
                    swap(a[i + 1], y);
                }
                else {
                    rep(j, i + 1, n - 2) {
                        if (a[j] > a[j + 1]) {
                            swap(a[j], y);
                            if (foo()) {
                                cout << "YES";
                                return;
                            }
                            swap(a[j], y);
                            swap(a[j + 1], y);
                            if (foo()) {
                                cout << "YES";
                                return;
                            }
                            swap(a[j + 1], y);
                            break;
                        }
                    }
                }
                swap(a[i], x);
            }
            // swap a[i+1] if i+1 is not last element
            if (i < n - 2) {
                swap(a[i + 1], x);
                if (foo()) {
                    cout << "YES";
                    return;
                }
                if (a[i + 1] > a[i + 2]) {
                    swap(a[i + 2], y);
                    if (foo()) {
                        cout << "YES";
                        return;
                    }
                    swap(a[i + 2], y);
                }
                else {
                    rep(j, i + 2, n - 2) {
                        if (a[j] > a[j + 1]) {
                            swap(a[j], y);
                            if (foo()) {
                                cout << "YES";
                                return;
                            }
                            swap(a[j], y);
                            swap(a[j + 1], y);
                            if (foo()) {
                                cout << "YES";
                                return;
                            }
                            swap(a[j + 1], y);
                            break;
                        }
                    }
                }
                swap(a[i + 1], x);
            }
            break;
        }
    }
    irep(i, n - 1, 1) {
        if (a[i] < a[i - 1]) {
            {
                swap(a[i], y);
                if (foo()) {
                    cout << "YES";
                    return;
                }
                if (a[i] < a[i - 1]) {
                    swap(a[i - 1], x);
                    if (foo()) {
                        cout << "YES";
                        return;
                    }
                    swap(a[i - 1], x);
                }
                else {
                    irep(j, i - 1, 1) {
                        if (a[j] < a[j - 1]) {
                            swap(a[j], x);
                            if (foo()) {
                                cout << "YES";
                                return;
                            }
                            swap(a[j], x);
                            swap(a[j - 1], x);
                            if (foo()) {
                                cout << "YES";
                                return;
                            }
                            swap(a[j - 1], x);
                            break;
                        }
                    }
                }
                swap(a[i], y);
            }
            if (i > 1) {
                swap(a[i - 1], y);
                if (foo()) {
                    cout << "YES";
                    return;
                }
                if (a[i - 1] < a[i - 2]) {
                    swap(a[i - 2], x);
                    if (foo()) {
                        cout << "YES";
                        return;
                    }
                    swap(a[i - 2], x);
                }
                else {
                    irep(j, i - 2, 1) {
                        if (a[j] < a[j - 1]) {
                            swap(a[j], x);
                            if (foo()) {
                                cout << "YES";
                                return;
                            }
                            swap(a[j], x);
                            swap(a[j - 1], x);
                            if (foo()) {
                                cout << "YES";
                                return;
                            }
                            swap(a[j - 1], x);
                            break;
                        }
                    }
                }
                swap(a[i - 1], y);
            }
            break;
        }
    }
    cout << "NO";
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
