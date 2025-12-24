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

ll GCD(ll x, ll y) {return (!y ? x : GCD(y, y % x));}

void solve()
{
    int n;
    cin >> n;
    vl a(n);
    ll tar = 0;
    rep(i, 0, n - 1)
    {
        cin >> a[i];
        tar += a[i];
    }
    if (tar % n)
    {
        cout << "No";
        return;
    }
    tar /= n;
    set<ll> arr;
    rep(i, 0, 31) arr.insert(1ll << i);
    map<ll, int> give, take;
    rep(i, 0, n - 1)
    {
        if (a[i] == tar)
            continue;
        if (a[i] < tar && arr.find(tar - a[i]) != arr.end())
        {
            take[tar - a[i]]++;
            continue;
        }
        if (a[i] > tar && arr.find(a[i] - tar) != arr.end())
        {
            give[a[i] - tar]++;
            continue;
        }
        bool dun = 0;
        rep(j, 0, 31)
        {
            if (a[i] >= (1ll << j) && arr.find(tar - a[i] + (1ll << j)) != arr.end()
                    && (1ll << j) && (tar - a[i] + (1ll << j))
                    && (1ll << j) != (tar - a[i] + (1ll << j)))
            {
                dun = 1;
                give[1ll << j]++;
                take[tar - a[i] + (1ll << j)]++;
                break;
            }
            if (arr.find(a[i] + (1ll << j) - tar) != arr.end()
                    && (a[i] + (1ll << j) - tar) && (1ll << j)
                    && (a[i] + (1ll << j) - tar) != (1ll << j))
            {
                dun = 1;
                give[a[i] + (1ll << j) - tar]++;
                take[1ll << j]++;
                break;
            }
        }
        if (!dun)
        {
            cout << "No";
            return;
        }
    }
    // for (auto &itr : give)
    //     cout << "[" << itr.first << "," << itr.second << "]" << " ";
    // cout << "\n";
    // for (auto &itr : take)
    //     cout << "[" << itr.first << "," << itr.second << "]" << " ";
    // cout << "\n";
    for (auto &itr : give)
    {
        int x = min(itr.second, take[itr.first]);
        itr.second -= x;
        take[itr.first] -= x;
        x = itr.second;
        itr.second = 0;
        if (x % 2)
        {
            cout << "No";
            return;
        }
        give[itr.first * 2] += x / 2;
    }
    bool f = 1;
    for (auto &itr : take)
        if (itr.second)
            f = 0;
    if (f)
        cout << "Yes";
    else
        cout << "No";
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
