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
#define vvl vector<vector<long long>>
#define vpi vector<pair<int, int>>
#define pi pair<int, int>
#define vi vector<int>
#define vvi vector<vector<int>>
#define vvvi vector<vector<vector<int>>>
#define ll long long
#define INF 2e18
ll M = 1e9 + 7;

void solve()
{
    string s;
    cin >> s;
    int n = s.length(), l = 0;
    int x = -1, y = -1;
    rep(i, 0, n - 1)
    {
        if (s[i] == '+')
            l++;
        else if (s[i] == '-')
        {
            l--;
            if (x == l + 1)
            {
                x--;
                if (x < 2)
                    x = -1;
            }
            if (y == l + 1)
                y = -1;
        }
        else if (s[i] == '1')
        {
            if (y != -1)
            {
                cout << "NO";
                return;
            }
            x = l;
        }
        else if (s[i] == '0')
        {
            if (l < 2 || x == l)
            {
                cout << "NO";
                return;
            }
            if (y == -1)
                y = l;
        }
    }
    cout << "YES";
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
