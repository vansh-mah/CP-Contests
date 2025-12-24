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

ll M = 1000000007;

void solve(int T)
{
    string s;
    cin >> s;
    int n = s.length();
    int len = INT_MAX;
    irep(i, n - 1, 0)
    {
        if (s[i] >= '0' && s[i] <= '4')
            continue;
        i--;
        while (i >= 0 && s[i] == '9')
            i--;
        if (i == -1)
        {
            rep(j, 0, n) s[j] = '0';
            s = "1" + s;
            len = INT_MAX;
        }
        else
        {
            s[i]++;
            i++;
            len = i;
        }
    }
    rep(i, len, s.size())
        s[i] = '0';
    cout << s;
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