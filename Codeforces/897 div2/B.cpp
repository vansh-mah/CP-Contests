#include <bits/stdc++.h>

using namespace std;

#define ll long long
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
ll M = 1e9 + 7;

ll GCD(ll x, ll y) { return (y == 0 ? x : GCD(y % x, x)); }

void solve()
{
    int n;
    string s;
    cin >> n >> s;
    int diff = 0;
    for (int i = 0, j = n - 1; i < j; i++, j--)
        if (s[i] != s[j])
            diff++;
    rep(i, 0, n)
    {
        if (i == diff)
            cout << 1;
        else if (i < diff)
            cout << 0;
        else
        {
            int y = i - diff;
            int x = n - 2 * diff;
            if (y > x)
                cout << 0;
            else if (y % 2 == 0 || n % 2)
                cout << 1;
            else
                cout << 0;
        }
    }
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
