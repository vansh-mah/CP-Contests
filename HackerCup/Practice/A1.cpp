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
#define INF 1e9
ll M = 1e9 + 7;

void pt(int x, int T)
{
    cout << "Case #" << T << ": " << x;
    return;
}

void solve(int T)
{
    string s;
    cin >> s;
    set<char> v = {'A', 'E', 'I', 'O', 'U'};
    int n = s.length();
    int ans = INF;
    for (char ch = 'A'; ch <= 'Z'; ch++)
    {
        int cost = 0;
        rep(i, 0, n - 1)
        {
            if (ch == s[i])
                continue;
            if (v.find(ch) != v.end())
            {
                if (v.find(s[i]) != v.end())
                    cost += 2;
                else
                    cost++;
            }
            else
            {
                if (v.find(s[i]) != v.end())
                    cost++;
                else
                    cost += 2;
            }
        }
        ans = min(ans, cost);
    }
    pt(ans, T);
}

int main()
{
    cin.sync_with_stdio(false);
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    freopen("inputA1.txt", "r", stdin);
    freopen("outputA1.txt", "w", stdout);

    int t;
    cin >> t;
    for (int T = 1; T <= t; T++)
    {
        solve(T);
        cout << "\n";
    }
}
