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

using namespace std;

#define ll long long
#define rep(a, b, c) for (int(a) = (b); (a) < (c); ++(a))
#define irep(a, b, c) for (int(a) = (b); (a) >= (c); --(a))
#define INF 1e18

ll M = 1000000007;

bool issub(string s, string p)
{
    int n = s.length();
    rep(i, 0, n + 1)
    {
        bool f = 1;
        rep(j, 0, n) if (s[j] != p[i + j]) f = 0;
        if (f)
            return 1;
    }
    return 0;
}

void solve(int T)
{
    string s;
    cin >> s;
    int n = s.length();
    int x = 0, y = 0;
    for (int i = 0; i < n; i++)
        if (s[i] == ')')
            y++;
        else
            x++;
    string a(2 * n, '.'), b = a;
    rep(i, 0, n)
    {
        a[i] = '(';
        b[2 * i] = '(';
    }
    rep(i, 0, n)
    {
        a[i + n] = ')';
        b[2 * i + 1] = ')';
    }
    if (!issub(s, a))
        cout << "YES\n"
             << a;
    else if (!issub(s, b))
        cout << "YES\n"
             << b;
    else
        cout << "NO";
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
        solve(T);
        cout << "\n";
    }
}