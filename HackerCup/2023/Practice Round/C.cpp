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

int pos(map<int, int> &ct, int tar)
{
    int ex = -1, d = 2e9;
    for (auto &itr : ct)
    {
        if (2 * itr.first == tar)
        {
            if (itr.second % 2 == 0)
                continue;
            if (ex != -1)
                return d;
            ex = itr.first;
        }
        else
        {
            int x = tar - itr.first, y = ct[x];;
            if (x <= 0)
                return d;
            if (itr.second == y)
                continue;
            if (abs(itr.second - y) > 1)
                return d;
            if (itr.second > y)
            {
                if (ex == x)
                    continue;
                if (ex != -1)
                    return d;
                ex = x;
            }
            else
            {
                if (ex == itr.first)
                    continue;
                if (ex != -1)
                    return d;
                ex = itr.first;
            }
        }
    }
    return ex;
}

void solve()
{
    int n, ans = 2e9;
    cin >> n;
    vl a(2 * n - 1);
    map<int, int> ct;
    rep(i, 0, 2 * n - 2)
    {
        cin >> a[i];
        ct[a[i]]++;
    }
    sort(a.begin(), a.end());
    if (n == 1)
    {
        cout << 1;
        return;
    }
    ans = min(ans, pos(ct, a[0] + a[2 * n - 2]));
    ans = min(ans, pos(ct, a[0] + a[2 * n - 3]));
    ans = min(ans, pos(ct, a[1] + a[2 * n - 2]));
    if (ans == 2e9)
        ans = -1;
    cout << ans;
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
        cout << "Case #" << TT << ": ";
        solve();
        cout << "\n";
    }
}
