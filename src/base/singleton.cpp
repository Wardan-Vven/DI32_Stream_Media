#include"TTime.h"
#include "Singleton.h"
#include<iostream>
using namespace tmms::base;
class A: public tmms::base::Singleton<A>
{
    public:
        void print()
        {
        std::cout<<"This is A!!!"<<std::endl;
        };
         A()=default;
        ~A()=default;

};
int main(int argc,char **argv)
{
auto &sA=tmms::base::Singleton<A>::Instance(); 
sA->print();
return 0;
}