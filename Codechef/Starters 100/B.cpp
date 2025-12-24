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
#define vvpi vector<vector<pair<int,int>>>

ll M = 1e9 + 7;

int GCD(int x, int y) { return y == 0 ? x : GCD(y, x % y); }

vi four = {3, 4, 1, 2 };
vi five = {3, 4, 5, 1, 2};
vi six = {3, 4, 5, 6, 2, 1 };
vi seven = {3, 4, 5, 6, 7, 1, 2};

void solve()
{
    int n;
    cin >> n;
    if (n <= 3)
    {
        cout << -1;
        return;
    }
    int j = 1;
    if (n % 4)
    {
        int x = n % 4;
        x += 4;
        if (x == 5)
        {
            rep(i, 0, 4) cout << five[i] << " ";
        }
        if (x == 6)
        {
            rep(i, 0, 5) cout << six[i] << " ";
        }
        if (x == 7)
        {
            rep(i, 0, 6) cout << seven[i] << " ";
        }
        j += x;
    }
    while (j < n)
    {
        rep(i, 0, 3) cout << j + four[i] - 1 << " ";
        j += 4;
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

    int tt;
    cin >> tt;
    for (int ttt = 1; ttt <= tt; ttt++)
    {
        solve();
        cout << "\n";
    }
}
