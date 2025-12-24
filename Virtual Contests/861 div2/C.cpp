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

void solve()
{
    ll x, y;
    cin >> x >> y;
    string S, P, s, p;
    while (x)
    {
        s += (char)('0' + (x % 10));
        x /= 10;
    }
    while (y)
    {
        p += (char)('0' + (y % 10));
        y /= 10;
    }
    while (s.length() < p.length())
        s += "0";
    reverse(s.begin(), s.end());
    reverse(p.begin(), p.end());
    S = s;
    P = p;
    string ans = "#";
    rep(len, 1, 10)
    {
        rep(j, 0, 10 - len)
        {
            s = S;
            p = P;
            char l = '0' + j, r = '0' + j + len - 1;
            int i = 0, f = 1;
            while (i < s.length() && s[i] == p[i])
            {
                if (s[i] < l || s[i] > r)
                {
                    f = 0;
                    break;
                }
                i++;
            }
            if (!f)
                continue;
            if (i == s.length())
            {
                ans = s;
                break;
            }
            f = 0;
            for (char ch = l; ch <= r; ch++)
            {
                if (ch > s[i] && ch < p[i])
                {
                    ans = "";
                    rep(j, 0, i - 1) ans += s[j];
                    rep(j, i, s.length() - 1)
                        ans += ch;
                    f = 1;
                    break;
                }
            }
            if (f)
                break;
            int t = i, siu = 0;
            if (!i && s[i] == '0')
            {
                siu = 1;
                while (s[i] == '0')
                    i++;
            }
            if ((s[i] >= l && s[i] <= r) || siu)
            {
                f = 0;
                if (!siu)
                    i++;
                while (i < s.length())
                {
                    if (s[i] > r)
                        break;
                    if (s[i] < r)
                    {
                        ans = "";
                        rep(j, 0, i - 1) ans += s[j];
                        rep(j, i, s.length() - 1)
                            ans += r;
                        f = 1;
                        break;
                    }
                    i++;
                }
                if (i == s.length())
                {
                    ans = s;
                    f = 1;
                }
                if (f)
                    break;
            }
            i = t;
            if (p[i] >= l && p[i] <= r)
            {
                f = 0;
                i++;
                while (i < p.length())
                {
                    if (p[i] < l)
                        break;
                    if (p[i] > l)
                    {
                        ans = "";
                        rep(j, 0, i - 1) ans += p[j];
                        rep(j, i, p.length() - 1)
                            ans += l;
                        f = 1;
                        break;
                    }
                    i++;
                }
                if (i == p.length())
                {
                    ans = p;
                    f = 1;
                }
                if (f)
                    break;
            }
        }
        if (ans != "#")
            break;
    }
    x = 0;
    rep(i, 0, s.length() - 1) x = x * 10 + (ans[i] - '0');
    cout << x;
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
