#include <bits/stdc++.h>
#include <inttypes.h>

#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace __gnu_pbds;
#define ordered_set tree<int, null_type,less<int>, rb_tree_tag,tree_order_statistics_node_update>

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

//---------------------------------------------//
ll getrandom(int range)
{
    random_device dev;
    mt19937 rng(dev());
    uniform_int_distribution<mt19937::result_type> dist6(0, range);
    return dist6(rng);
}
ll gcd(ll XX, ll YY) { return YY == 0 ? XX : gcd(YY, XX % YY);}
ll exppow(ll XX, ll YY)
{
    XX %= M;
    ll ret = 1;
    while (YY > 0) {
        if (YY % 2)
            ret = (ret * XX) % M;
        XX = (XX * XX) % M;
        YY /= 2;
    }
    return ret;
}
ll fracmod(ll XX, ll YY)
{
    ll ZZ = gcd(XX, YY);
    XX = XX / ZZ;
    YY = YY / ZZ;
    return (XX * exppow(YY, M - 2)) % M;
}
//---------------------------------------------//

int n, m;
vector<string> a;
vvi p;
vpi cur;
bool v[3001][3001], emti[3001][3001];
int d[4][2] = {{ -1, 0}, {0, -1}, {1, 0}, {0, 1}};

bool isval(int x, int y)
{
    return x >= 0 && x < n && y >= 0 && y < m;
}

int dfs(int x, int y, int w)
{
    p[x][y] = w;
    cur.pb({x, y});
    v[x][y] = 1;
    int ret = 0;
    rep(i, 0, 3)
    {
        int nx = x + d[i][0], ny = y + d[i][1];
        if (isval(nx, ny) && a[nx][ny] == '.' && !emti[nx][ny])
        {
            emti[nx][ny] = 1;
            ret++;
        }
    }
    rep(i, 0, 3)
    {
        int nx = x + d[i][0], ny = y + d[i][1];
        if (isval(nx, ny) && !v[nx][ny] && a[nx][ny] == 'W')
            ret += dfs(nx, ny, w);
    }
    return ret;
}

void solve()
{
    cin >> n >> m;
    a.clear();
    a.resize(n);
    for (auto &x : a)
        cin >> x;
    memset(v, 0, sizeof v);
    p.assign(n, vi(m, -1));
    map<int, int> sz;
    int w = 0;
    rep(i, 0, n - 1)
    {
        rep(j, 0, m - 1)
        {
            if (a[i][j] == 'W' && !v[i][j])
            {
                memset(emti, 0, sizeof emti);
                cur.clear();
                int f = dfs(i, j, w), ct = cur.size();
                if (f <= 1)
                    sz[w] = ct;
                w++;
            }
        }
    }
    int ans = 0;
    rep(i, 0, n - 1)
    {
        rep(j, 0, m - 1)
        {
            if (a[i][j] == '.')
            {
                set<int> t;
                int xx = 0;
                rep(k, 0, 3)
                {
                    int x = i + d[k][0], y = j + d[k][1];
                    if (isval(x, y) && a[x][y] == 'W')
                        t.insert(p[x][y]);
                }
                for (auto &itr : t)
                    if (sz.find(itr) != sz.end())
                        xx += sz[itr];
                ans = max(ans, xx);
            }
        }
    }
    cout << ans;
}

// static void main2() {


// }

// static void run_with_stack_size(void (*func)(), size_t stsize) {
//     char *stack, *send;
//     stack = (char *)malloc(stsize);
//     send = stack + stsize - 16;
//     send = (char *)((uintptr_t)send / 16 * 16);
//     asm volatile(
//         "mov %%esp, (%0)\n"
//         "mov %0, %%esp\n"
//         :
//         : "r" (send));
//     func();
//     asm volatile(
//         "mov (%0), %%esp\n"
//         :
//         : "r" (send));
//     free(stack);
// }

int main()
{
    cin.sync_with_stdio(false);
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    // run_with_stack_size(main2, 64 * 1024 * 1024);

#ifndef ONLINE_JUDGE
    freopen("ready_go_part_2_input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);
#endif

    int ttt = 1;
    cin >> ttt;
    for (int TT = 1; TT <= ttt; TT++)
    {
        cout << "Case #" << TT << ": ";
        solve();
        cout << "\n";
    }
}
