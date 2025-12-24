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

vector<set<int>> adj;
vector<set<int>> songs;
map<string, int> m;
map<int, string> mm;
bool alive[8000000];

void ppt(set<int> &t)
{
    for (auto &x : t)
        cout << mm[x] << " ";
    cout << "\n";
}

void merge(int u, int v)
{
    swap(adj[u], adj[v]);
    adj[v].clear();
    for (auto &x : songs[v])
        songs[u].insert(x);
    songs[v].clear();
}

set<int> dfs(int u)
{
    set<int> ret;
    if (!adj[u].size())
    {
        for (auto &s : songs[u])
            if (alive[s])
                ret.insert(s);
        cout << u + 1 << " : ";
        ppt(ret);
        return ret;
    }
    int child = adj[u].size();
    map<int, int> ct;
    for (auto &s : songs[u])
        ct[s]++;
    for (auto &v : adj[u])
    {
        set<int> s = dfs(v);
        for (auto &x : s)
            ct[x]++;
    }
    for (auto &itr : ct)
        if (alive[itr.first] && itr.second >= child)
            ret.insert(itr.first);
        else
            alive[itr.first] = 0;
    cout << u + 1 << " : ";
    ppt(ret);
    return ret;
}

void solve()
{
    cout << "\n";
    int n;
    cin >> n;
    adj.clear();
    songs.clear();
    adj.resize(n);
    songs.resize(n);
    m.clear();
    mm.clear();
    rep(i, 1, n - 1)
    {
        int p;
        cin >> p;
        adj[p - 1].insert(i);
    }

    int cur = 0;
    memset(alive, 0, sizeof(alive));
    rep(i, 0, n - 1)
    {
        int q;
        cin >> q;
        while (q--)
        {
            string s;
            cin >> s;
            if (m.find(s) == m.end())
            {
                m[s] = cur;
                mm[cur++] = s;
            }
            songs[i].insert(m[s]);
        }
    }

    rep(i, 0, n - 1)
    {
        while (adj[i].size() == 1)
            merge(i, *adj[i].begin());
    }
    rep(i, 0, n - 1)
    {
        if (!adj[i].size() && songs[i].size())
        {   cout << i + 1 << "\n";            for (auto &s : songs[i])
                alive[s] = 1;
        }
    }
    cout << dfs(0).size();
}

static void main2() {

#ifndef ONLINE_JUDGE
    freopen("input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);
#endif

    int tt = 1;
    cin >> tt;
    for (int TT = 1; TT <= tt; TT++)
    {
        cout << "Case #" << TT << ": ";
        solve();
        cout << "\n";
    }
}

static void run_with_stack_size(void (*func)(), size_t stsize) {
    char *stack, *send;
    stack = (char *)malloc(stsize);
    send = stack + stsize - 16;
    send = (char *)((uintptr_t)send / 16 * 16);
    asm volatile(
        "mov %%esp, (%0)\n"
        "mov %0, %%esp\n"
        :
        : "r" (send));
    func();
    asm volatile(
        "mov (%0), %%esp\n"
        :
        : "r" (send));
    free(stack);
}

int main()
{
    cin.sync_with_stdio(false);
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    run_with_stack_size(main2, 64 * 1024 * 1024);
}
