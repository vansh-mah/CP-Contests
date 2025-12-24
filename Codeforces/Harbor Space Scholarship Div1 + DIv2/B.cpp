#include <iostream>
#include <string>
#include <vector>
#include <set>
#include <map>
#include <utility>
#include <algorithm>
#include <math.h>
#include <cmath>
#include <iomanip>
#include <numeric>
#include <queue>
#include <climits>
#include <cfloat>
#include <sstream>
#include <stack>
#include <unordered_set>
#include <unordered_map>
#include <bitset>
#include <random>
#include <chrono>

using namespace std;

#define rep(a, b, c) for (int(a) = (b); (a) <= (c); ++(a))
#define irep(a, b, c) for (int(a) = (b); (a) >= (c); --(a))
#define vpl vector<pair<long long, long long>>
#define pl pair<long long, long long>
#define vl vector<long long>
#define vpi vector<pair<int, int>>
#define pi pair<int, int>
#define vi vector<int>
#define vvi vector<vector<int>>
#define ll long long
#define INF 1e18
ll M = 1e9 + 7;

void solve()
{
    int n, k;
    string s;
    cin >> n >> k >> s;
    string p = "", q = "";
    rep(i, 0, n - 1)
    {
        if (i % 2)
            p += s[i];
        else
            q += s[i];
    }
    sort(s.begin(), s.end());
    sort(p.begin(), p.end());
    sort(q.begin(), q.end());
    if (k % 2 == 0)
        cout << s;
    else
    {
        int i = 0, j = 0, t = 0;
        while (t < n)
        {
            if (t % 2)
                cout << p[i++];
            else
                cout << q[j++];
            t++;
        }
    }
}

int main()
{
    cin.sync_with_stdio(false);
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int t;
    cin >> t;
    for (int T = 1; T <= t; T++)
    {
        solve();
        cout << "\n";
    }
}