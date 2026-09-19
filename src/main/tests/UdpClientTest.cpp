#include"network/net/Event.h"
#include"network/net/EventLoop.h"
#include"network/net/EventLoopThread.h"
#include"network/base/Network.h"
#include"network/UdpClient.h"
#include<iostream>

using namespace tmms::network;

EventLoopThread eventloopthread;

void SendMessage(const UdpSocketPtr &sock)
{
    std::string msg;
    msg.resize(1024);
    struct sockaddr_in6 peer_sock;
    socklen_t peer_sock_len=sizeof(peer_sock);
    sock->PeerAddr().GetSockAddr((struct sockaddr*)&peer_sock);

    while(read(1,(void*)msg.data(),msg.size())>0||msg!="quit")
    {
        sock->Send((const char*)msg.data(),msg.size(),(struct sockaddr*)&peer_sock,peer_sock_len);
        
    }
}
int main(int argc,char** argv)
{
    eventloopthread.Run();
    EventLoop* loop=eventloopthread.Loop();
    while (loop)
    {
        std::vector<UdpClient> list;
        InetAddress server("192.168.31.176:34444");
        std::shared_ptr<UdpClient> client=std::make_shared<UdpClient>(loop,server);
        client->SetRecvMsgCallback([](const InetAddress &addr,MsgBuffer &buf)
        {
            std::cout<<"host"<<addr.ToIpPort()<<"msg:"<<buf.peek()<<std::endl;
            buf.retrieveAll();
        });

        client->SetCloseCallback([](const UdpSocketPtr &con)
        {
            if(con)
            {
                std::cout<<"host:"<<con->PeerAddr().ToIpPort()<<"closed:"<<std::endl;
                NETWORK_TRACE<<"CLOSE CALLBACK";
            }
        });
        client->SetWriteCompleteCallback([](const UdpSocketPtr &con)
        {
            if(con)
            {
                std::cout<<"host:"<<con->PeerAddr().ToIpPort()<<"write complete"<<::std::endl;
            }
        });
        client->SetConnectedCallback([&client](const UdpSocketPtr&con,bool connected)
        {
            if(connected)
            {
               client->Send("hello i am chris",strlen("hello i am chris"));
            }
        });
      
        client->Connect();
        std::thread second_thread([&client]()
    {
        SendMessage(client);
    });
        second_thread.join();
        while (1)
        {
            std::this_thread::sleep_for(std::chrono::microseconds(1000));
        }
    }
    return 0;
}