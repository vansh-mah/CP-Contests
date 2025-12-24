#include <bits/stdc++.h>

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
ll M = 1e9 + 7;

// AAAAABAAAAABABAAAAAABAAAAA

void solve()
{
    string s;
    cin >> s;
    int n = s.length();
    int ac = 0, bc = 0, f = 0;
    rep(i, 0, n - 1)
    {
        if (s[i] == 'A')
            ac++;
        else
            bc++;
        if (i && s[i] == s[i - 1] && s[i] == 'B')
            f = 1;
    }
    if (!ac || !bc)
    {
        cout << 0;
        return;
    }
    if (f || s[0] == 'B' || s[n - 1] == 'B')
    {
        cout << ac;
        return;
    }
    int len = INT_MAX, cur;
    rep(i, 0, n - 1)
    {
        if (s[i] == 'B')
            continue;
        cur = 1;
        while (i < n - 1 && s[i + 1] != 'B')
        {
            i++;
            cur++;
        }
        len = min(len, cur);
    }
    cout << ac - len;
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
    for (int TT = 1; TT <= tt; TT++)
    {
        solve();
        cout << "\n";
    }
}
