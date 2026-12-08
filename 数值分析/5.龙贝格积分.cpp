#include<bits/stdc++.h>
using namespace std;


double f(double x) 
{
    if(x==0.0) return 1.0;
    return sin(x)/x;
}


int main()
{
    cout<<"请输入积分区间"<<endl;
    double a,b; cin>>a>>b;
    cout<<"请输入迭代次数"<<endl;
    int n; cin>>n; // n=4

    vector<vector<double>> t(n+1, vector<double>(n+1,0.0));
    t[0][0]=(b-a)/2.0*(f(a)+f(b));
    double h=b-a;

    for(int j=1;j<n;j++)
    {
        h/=2;
        double sum=0;
        for(int i=1;i<=(1<<(j-1));i++) sum+=f(a+(2*i-1)*h);
        t[j][0]=1.0/2.0*t[j-1][0]+h*sum;
    }

    for(int k=1;k<n;k++)
    {
        for(int j=0;j<(n-k);j++)
        {
            t[j][k]=t[j+1][k-1]+(t[j+1][k-1]-t[j][k-1])/(pow(4,k)-1);
        }
    }

    printf("%.10lf\n",t[0][n-1]);
    return 0;
}    