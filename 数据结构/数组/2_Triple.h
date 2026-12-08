#ifndef TRIPLE_H
#define TRIPLE_H


#include<bits/stdc++.h>
using namespace std;
typedef int Status;
#define OK 1
#define ERROR 0


template<class T>
class Triple {
public:
    int i;
    int j;
    T e;
public:
    Triple() {i=0,j=0,e=0;}
    Triple(int row, int col, T e)
    {
        this->i=row; this->j=col; this->e=e;
    }
    bool operator<(const Triple& triple);
    bool operator==(const Triple& triple);
    friend std::ostream& operator<<(std::ostream& out, Triple& triple);
    friend std::istream& operator>>(std::istream& in, Triple& triple);
};


template <class T>
bool Triple<T>:: operator<(const Triple<T>& triple)
{
    if(this->i<triple.i) return true;
    else if(this->i==triple.i)
    {
        if(this->j<triple.j) return true;
        else return false;
    }
    else return false;
}

template <class T>
bool Triple<T>::operator==(const Triple<T>& triple)
{
    if((this->i==triple.i)&&(this->j==triple.j)) return true;
    else return false;
}

template <class T>
ostream& operator<<(ostream& out, Triple<T>& triple)
{
    out << "(" << triple.i << ", " << triple.j << ", " << triple.e << ")";
    return out;
}

template <class T>
istream& operator>>(istream& in, Triple<T>& triple)
{
    in >> triple.i >> triple.j >> triple.e;
    return in;
}


#endif 