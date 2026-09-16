#include"network/DnsService.h"

#include<iostream>
using namespace tmms::network;

int main(int argc,char**argv)
{
    std::vector<InetAddressPtr> list;
    sDnsService->Start();
    sDnsService->AddHost("www.baidu.com");
    std::this_thread::sleep_for(std::chrono::milliseconds(2000));
    list=sDnsService->GetHostAddress("www.baidu.com");
    for(auto &i:list)
    {
        std::cout<<"ip:"<<i->IP()<<std::endl;
    }
}