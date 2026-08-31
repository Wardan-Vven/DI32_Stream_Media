#include"network/net/Acceptor.h"
#include"network/net/Event.h"
#include"network/net/EventLoop.h"
#include"network/net/EventLoopThread.h"

#include<iostream>


using namespace tmms::network;

EventLoopThread eventloopthread;
std::thread th;

int main(int argc,char** argv)
{
    eventloopthread.Run();
    EventLoop* loop=eventloopthread.Loop();
    while (loop)
    {
        InetAddress server("192.168.1.5:34444");
        auto acceptor=std::make_shared<Acceptor>(loop,server);
        acceptor->SetAcceptCallback([](int fd,const InetAddress &addr)
    {
        std::cout<<"host:"<<addr.ToIpPort()<<std::endl;
    });
    acceptor->Start();
    while (1)
    {
        std::this_thread::sleep_for(std::chrono::microseconds(1000));
    }
    
    }

    
    
}