#include"network/net/Event.h"
#include"network/net/EventLoop.h"
#include"network/net/EventLoopThread.h"
#include"network/base/Network.h"
#include"network/UdpServer.h"
#include"network/net/UdpSocket.h"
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
        InetAddress listen("192.168.31.176:34444");
        std::shared_ptr<UdpServer> server=std::make_shared<UdpServer>(loop,listen);
        server->SetRecvMsgCallback([&server](const InetAddress &addr,MsgBuffer &buf)
        {
            std::cout<<"host:"<<addr.ToIpPort()<<buf.peek()<<std::endl;
            struct sockaddr_in6 sock_addr;
            addr.GetSockAddr((struct sockaddr*)&sock_addr);
            server->Send(buf.peek(),buf.readableBytes(),(struct sockaddr*)&sock_addr,sizeof(sock_addr));
            buf.retrieveAll();
        });
        server->SetCloseCallback([](const UdpSocketPtr &con)
        {
            if(con)
            {
                std::cout<<"host:"<<con->PeerAddr().ToIpPort()<<std::endl;
            }
        });
        server->Start();
        while (1)
        {
            std::this_thread::sleep_for(std::chrono::microseconds(1000));
        }
    }
    return 0;
}