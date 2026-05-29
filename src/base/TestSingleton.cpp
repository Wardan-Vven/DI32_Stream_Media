#include"Singleton.h"
#include<iostream>
using namespace ttms::base;
class A:public:Noncopyable
{
    public:
    A()=default;
    ~A()=default;
    void print()
    {
        std::cout<<"This is A!!!"<<std::endl;
    }

}
auto sA=ttms::base::Singleton<A>::Instance();