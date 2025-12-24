#include <iostream>
#include <vector>
#include <set>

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
    int n, x;
    cin >> n;
    set<int> arr;
    rep(i, 0, 2 * n) arr.insert(i);
    rep(i, 1, n)
    {
        cin >> x;
        arr.erase(x);
    }
    rep(i, 1, 2 * n - 1)
    {
        if (i % 2)
        {
            x = *arr.begin();
            cout << x << "\n";
            cout.flush();
            arr.erase(x);
        }
        else
        {
            cin >> x;
            if (x == -1)
                return;
            if (x == -2)
                exit(0);
            arr.insert(x);
        }
    }
}

int main()
{
    cin.sync_with_stdio(false);
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    // #ifndef ONLINE_JUDGE
    //     freopen("input.txt", "r", stdin);
    //     freopen("output.txt", "w", stdout);
    // #endif

    int t;
    cin >> t;
    for (int T = 1; T <= t; T++)
    {
        solve();
        cout << "\n";
    }
}
