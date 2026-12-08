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
    int n; cin>>n;
    vector<int> a(n),b(n);
    int odd_a=0,odd_b=0;
    for(int i=0;i<n;i++) 
    {
        cin>>a[i];
        if(a[i]&1) odd_a++;
    }
    for(int i=0;i<n;i++)
    {
        cin>>b[i];
        if(b[i]&1) odd_b++;
    }


    if(odd_a!=odd_b)
    {
        cout<<"No"<<endl;
        return;
    }

    sort(a.begin(),a.end());
    sort(b.begin(),b.end());
    if(a==b) 
    {
        cout<<"Yes"<<endl;
        return;
    }

    bool a_has=false,b_has=false;
    
    for(int i=0;i<n-1;i++) 
    {
        if(a[i]+1==a[i+1]) a_has=true;
        if(a_has) break;
    }
    for(int i=0;i<n-1;i++) 
    {
        if(b[i]+1==b[i+1]) b_has=true;
        if(b_has) break;
    }


    if(a_has&&b_has)
    {
        cout<<"Yes"<<endl;
        return;
    }
    cout<<"No"<<endl;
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