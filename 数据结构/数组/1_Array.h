#ifndef ARRAY_H
#define ARRAY_H


#include<bits/stdc++.h>
using namespace std;
typedef int Status;
#define OK 1
#define ERROR 0


template <class T>
class Array 
{
public:
    int dim;            // 数组维数 n
    int* bounds;        // 各维长度 b1..bn
    int* constants;     // 映像函数常数 Ci  在每一维上，往前走“1步”，在真实的一维内存里需要跨过多少个元素。
    T*   base;          // 数组元素基址
    long totals;        // 数组元素总数 = b1*b2*...* bn
    
    Array();            // 构造：空数组
    Array(int n, ...);  // 构造：创建与初始化n维数组，变参为各维长度 b1..bn
    ~Array();           // 析构：释放构造函数申请的空间
    
    template <class... Index> // 可变参数模板：可以接受任意数量、任意组合的类型
    Status Value(T &e, Index... index) const;
    
    template <class... Index>
    Status Assign(T e, Index... index);

private:
    Status Locate(int *inds, int &off) const;
};


template <class T>
Array<T>::Array() : dim(0), bounds(nullptr), constants(nullptr), base(nullptr), totals(0) {}


template <class T>
Array<T>::Array(int n, ...) 
{
    if(n<=0) return;    // 维数非法，保持为空数组
    int *tmp=new int[n];
    
    
    // 输入每个维度长度
    va_list ap;
    va_start(ap,n);
    long elemtotal = 1;
    for (int i=0; i<n;i++) 
    {
        tmp[i] = va_arg(ap,int);
        if (tmp[i] <= 0)
            { va_end(ap); delete[] tmp; return; }
        elemtotal *= tmp[i];
    }
    va_end(ap);


    dim=n;
    bounds=tmp;
    constants=new int[n];
    
    // 计算映像函数常数
    constants[n - 1]=1;
    for(int i=n-2;i>=0;i--) constants[i]=constants[i+1]*bounds[i+1];
    
    totals=elemtotal;
    base=new T[elemtotal];
}


template <class T>
Array<T>::~Array() {
    if (base)      { delete[] base;      base = nullptr; }
    if (bounds)    { delete[] bounds;    bounds = nullptr; }
    if (constants) { delete[] constants; constants = nullptr; }
    dim = 0;
    totals = 0;
}


template <class T>
Status Array<T>::Locate(int *inds, int &off) const 
{
    off=0;
    if(dim<=0 || base==nullptr) return ERROR;

    for (int i=0;i<dim;i++) {
        if (inds[i]<0 ||inds[i]>=bounds[i]) return ERROR; // 下标越界
        off+=inds[i]*constants[i];
    }
    return OK;
}
//                              n      n
// LOC(j1,j2,…,jn)=LOC(0,0,…,0)+∑ ji * ∏ Bk*L
//                              i=1    k=i+1



// 多维数组读取操作
template <class T>
template <class... Index>
Status Array<T>::Value(T &e, Index... index) const {
    int inds[] = { (int)index..., 0 };
    int off;
    if (Locate(inds, off) != OK) return ERROR;
    e = base[off];
    return OK;
}

// 多维数组赋值操作
template <class T>
template <class... Index>
Status Array<T>::Assign(T e, Index... index) {
    int inds[] = { (int)index..., 0 };
    int off;
    if (Locate(inds, off) != OK) return ERROR;
    base[off] = e;
    return OK;
}

#endif 