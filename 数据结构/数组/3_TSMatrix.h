#ifndef TSMATRIX_H
#define TSMATRIX_H


#include<bits/stdc++.h>
#include"2_Triple.h"
using namespace std;
typedef int Status;
const int MAXSIZE=1e5+10;
#define OK 1
#define ERROR 0


template<class T>
class TSMatrix {
public:
    Triple<T> data[MAXSIZE + 1];
    int rows; //行数值
    int cols; //列数值
    int nums; //该非零元素的个数
public:
    TSMatrix();
    ~TSMatrix();
    TSMatrix(T *A, int rows, int cols);
    void TransMatrix(TSMatrix &M);
    void FastTransMatrix(TSMatrix &M);
    void DispMatrix(std::string name);
    void Add(TSMatrix &M, TSMatrix &N);
    void Sub(TSMatrix &M, TSMatrix &N);
};


template <class T>
void TSMatrix<T>::FastTransMatrix(TSMatrix &M)
{
    rows=M.cols; cols=M.rows; nums=M.nums;
    int num[MAXSIZE], pot[MAXSIZE];
    if(M.nums)
    {
        for(int col=0;col<M.cols;col++) num[col]=0;
        for(int t=0;t<M.nums;t++) num[M.data[t].j]++; // 统计 M 中每一列的非零元个数
        
        pot[0]=0;
        for(int col=1;col<M.cols;col++) pot[col]=pot[col-1]+num[col-1];
            
        for(int p=0;p<M.nums;p++)
        {
            int col=M.data[p].j;
            int q=pot[col];
            data[q].i=M.data[p].j; data[q].j=M.data[p].i;
            data[q].e=M.data[p].e;
            ++pot[col];
        }
    }
}

template< class T>
void TSMatrix<T>::Add(TSMatrix &M, TSMatrix &N)
{
    Triple<T> *Mstart, *Mend, *Nstart, *Nend, *Qhead, *Qend;
    if ((M.rows != N.rows) || (M.cols != N.cols)) return;
    rows = M.rows;
    cols = N.cols;
    Mstart = &M.data[0];
    Mend = &M.data[M.nums - 1];
    Nstart = &N.data[0];
    Nend = &N.data[N.nums - 1];
    Qhead = Qend = this->data;
    while (Mstart <= Mend && Nstart <= Nend)
    {
        if(*Mstart<*Nstart)
            *Qend++=*Mstart++;
        else if(*Mstart==*Nstart)
        {
            T e=(*Mstart).e+(*Nstart).e;
            if(e)
            {
                Triple<T> triple((*Mstart).i,(*Mstart).j,e);
                *Qend++=triple;
            }
            Mstart++,Nstart++;
        }
        else
            *Qend++=*Nstart++;
    }
    while (Nstart <= Nend)
        *Qend++ = *Nstart++;
    while (Mstart <= Mend)
        *Qend++ = *Mstart++;
    this->nums = Qend - Qhead;
}

#endif 