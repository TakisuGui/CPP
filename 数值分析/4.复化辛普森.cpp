#include<bits/stdc++.h>
using namespace std;
const int N=1e3+10;

// 计算 sin x / x 在 0 到 1 的定积分

double f(double x) 
{
    if(x==0) return 1.0;
    return sin(x)/x;
}

int main()
{
    cout<<"请输入积分区间"<<endl;
    double a,b; cin>>a>>b;
    cout<<"请输入区间总数"<<endl;
    int n; cin>>n;

    double h=(b-a)/n/2; double cur=a;
    vector<double> fx(N);
    for(int i=0;i<2*n+1;i++) 
    {
        fx[i]=f(cur);
        cur+=h;
    }
    
    double sum1=0,sum2=0;
    for(int i=2;i<2*n;i+=2) sum1+=fx[i];
    for(int i=1;i<2*n;i+=2) sum2+=fx[i];

    double ans=h/3*(f(a)+f(b)+2*sum1+4*sum2);
    printf("%.10lf",ans);
    return 0;
}
 