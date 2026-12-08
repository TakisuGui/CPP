#include <iostream>
#include <vector>
#include <queue>
using namespace std;
typedef long long ll;
#define endl "\n"
const int N=1e5+10;

vector<int> edges[N];
vector<int> in(N,0);
vector<int> ans;

void solve()
{
    int n,m; cin>>n>>m;
    
    for(int i=1;i<=m;i++)
    {
        int u,v; cin>>u>>v;
        edges[u].push_back(v);
        in[v]++;
    }

    priority_queue<int, vector<int>, greater<int>> pq;
    for(int i=0;i<n;i++) if(in[i]==0) pq.push(i);
    
    while(!pq.empty())
    {
        auto first=pq.top(); pq.pop();
        ans.push_back(first);

        for(auto e : edges[first])
        {
            in[e]--;
            if(in[e]==0) pq.push(e);
        }
    }

    if(ans.size()<n)
    {
        cout<<"NO"<<endl;
        return;
    }
    else
    {
        int i=0;
        for(auto p : ans)
        {
            if(i!=0) cout<<" ";
            cout<<p; i++;
        }
    }
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);

    ll t; t=1;
    while(t--)
    {
        solve();
    }

    return 0;
}
