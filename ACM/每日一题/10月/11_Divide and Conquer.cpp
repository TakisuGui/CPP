#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
using ull=unsigned long long;
#define endl "\n"
#define int ll
const int N=1e5+10;
const int MOD=998244353;


void solve()
{
    int n, q;
    cin >> n >> q;
    vector<pair<int,int>> seg(q);
    for (auto &[l, r] : seg) cin >> l >> r;

    // 贪心：最大不相交区间数 M
    sort(seg.begin(), seg.end(), [](auto &a, auto &b) {
        return a.second < b.second; // 按 r 升序
    });
    int M = 0, last = 0; // last = 上一个选中的 r；位置从 1 起，初始 0 即可
    for (auto [l, r] : seg) {
        if (l > last) {
            ++M;
            last = r;
        }
    }

    if (M == 0) { cout << 0 << "\n"; return; }
    int ans = 0;
    while ((1LL << ans) <= M) ++ans; // floor(log2 M)+1
    // 等价写法：ans = 32 - __builtin_clz(M); 当 M>0
    cout << ans << "\n";

}


signed main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);

    ll t; cin>>t;
    while(t--)
    {
        solve();
    }

    return 0;
}
