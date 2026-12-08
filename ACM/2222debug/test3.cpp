#include <iostream>
#include <queue>
#include <vector>
#include <string>
using namespace std;


struct Node {
    int w, id;
    bool operator<(const Node &o) const {
        if (w != o.w) return w > o.w;
        return id > o.id;
    }
};

int main() 
{

    int n; cin>>n;

    int maxNodes=2*n+5;
    vector<int> w(maxNodes,0);
    vector<int> par(maxNodes,0);
    vector<int> isLeft(maxNodes,0);

    priority_queue<Node> pq;

    for (int k=1; k<=n;k++){
        cin>>w[k];
        pq.push({w[k],k});
    }

    if (n==1) {
        cout<<"0\n";
        cout<<"WPL = 0\n";
        return 0;
    }

    int total=n;
    long long wpl=0;

    while(pq.size()>1) {
        Node a = pq.top(); pq.pop();  
        Node b = pq.top(); pq.pop();

        int nw = ++total;
        w[nw]=a.w+b.w;
        par[a.id]=nw; isLeft[a.id]=1;
        par[b.id]=nw; isLeft[b.id]=0;

        wpl+=w[nw];
        pq.push({w[nw],nw});
    }

    int root=total;

    // 每个叶子回溯到根，左0右1，反向输出
    for (int k=1; k<=n;k++) {
        string code;
        int p = k;
        while (p != root) {
            code.push_back(isLeft[p] ? '0' : '1');
            p = par[p];
        }
        for (int t = (int)code.size() - 1; t >= 0; t--)
            cout << code[t];
        cout << '\n';
    }
    cout << "WPL = " << wpl << '\n';

    return 0;
}