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

int dp[205][205][205];

void solve() {
	int a, b, c, d, ans = 0;
	cin >> a >> b >> c >> d;
	rep(i, 0, 15) {
		int p = a, q = b, r = c, s = d;
		if (i & 1) { p--; }
		if (i & 2) { q--; }
		if (i & 4) { r--; }
		if (i & 8) { s--; }
		if (p >= 0 && q >= 0 && r >= 0 && s >= 0) {
			ans = max(ans, s / 2 + dp[p][q][r]);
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

	dp[0][0][0] = 0;
	rep(i, 0, 200) {
		rep(j, 0, 200) {
			rep(k, 0, 200) {
				if (i || j || k) {
					dp[i][j][k] = 0;
					if (i) { dp[i][j][k] = max(dp[i][j][k], dp[i - 1][j][k]); }
					if (j) { dp[i][j][k] = max(dp[i][j][k], dp[i][j - 1][k]); }
					if (k) { dp[i][j][k] = max(dp[i][j][k], dp[i][j][k - 1]); }
					if (i % 2 == 1 && j % 2 == 1 && k % 2 == 1) { dp[i][j][k]++; }
					if (i % 2 == 0 && j % 2 == 0 && k % 2 == 0) { dp[i][j][k]++; }
				}
			}
		}
	}

	int tt = 1;
	cin >> tt;
	for (int TT = 1; TT <= tt; TT++) { solve(); cout << " \n"[TT != tt]; }
}
