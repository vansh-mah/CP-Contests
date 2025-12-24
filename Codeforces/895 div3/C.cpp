#include <bits/stdc++.h>

using namespace std;

#define ll long long
#define INF 1e9
#define pb push_back()
#define rep(a, b, c) for (int(a) = (b); (a) <= (c); ++(a))
#define irep(a, b, c) for (int(a) = (b); (a) >= (c); --(a))
#define pi pair<int, int>
#define pl pair<ll, ll>
#define vi vector<int>
#define vl vector<ll>
#define vpi vector<pair<int, int>>
#define vpl vector<pair<ll, ll>>
#define vvi vector<vector<int>>
#define vvl vector<vector<ll>>
ll M = 1e9 + 7;

int gcd(int a, int b)
{
    if (!a)
        return b;
    return gcd(b % a, a);
}

void solve()
{
    int l, r;
    cin >> l >> r;
    rep(i, 2, sqrt(r))
    {
        if (r % i == 0 && i > 1 && r / i > 1)
        {
            int x = r / i;
            cout << i << " " << i*(x - 1);
            return;
        }
    }
    if (r > l)
        r--;
    rep(i, 2, sqrt(r))
    {
        if (r % i == 0 && i > 1 && r / i > 1)
        {
            int x = r / i;
            cout << i << " " << i*(x - 1);
            return;
        }
    }
    cout << -1;
}

int main()
{
    cin.sync_with_stdio(false);
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

#ifndef ONLINE_JUDGE
    freopen("input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);
#endif

    int t;
    cin >> t;
    for (int T = 1; T <= t; T++)
    {
        solve();
        cout << "\n";
    }
}
