#include"network/net/Acceptor.h"
#include"network/net/Event.h"
#include"network/net/EventLoop.h"
#include"network/net/EventLoopThread.h"
#include"network/net/TcpConnection.h"

#include<iostream>

const char *http_response="HTTP/1.0 200 OK\r\nServer:ttm\r\nCotent-Type:text/html\r\nContent-Length:0\r\n\r\n";
using namespace tmms::network;

EventLoopThread eventloopthread;
std::thread th;

int main(int argc,char** argv)
{
    eventloopthread.Run();
    EventLoop* loop=eventloopthread.Loop();
    while (loop)
    {
        std::vector<TcpConnectionPtr> list;
        InetAddress server("192.168.31.176:34444");
        auto acceptor=std::make_shared<Acceptor>(loop,server);
        acceptor->SetAcceptCallback([&loop,&server,&list](int fd,const InetAddress &addr)
        {
        std::cout<<"host:"<<addr.ToIpPort()<<std::endl;
        TcpConnectionPtr connection=std::make_shared<TcpConnection>(loop,fd,server,addr);
        connection->SetRecvMsgCallback([](const TcpConnectionPtr& con,MsgBuffer &buf)
        {
        std::cout<<"recv msg:"<<buf.peek()<<std::endl;
        buf.retrieveAll();
        con->Send(http_response,strlen(http_response));
        });
        connection->SetCloseCallback([](const TcpConnectionPtr& con)
        {
            
        });
        connection->SetWriteCompleteCallback([&loop](const TcpConnectionPtr& con)
        {
            std::cout<<"write complete host:"<<con->PeerAddr().ToIpPort()<<std::endl;
            loop->DelEvent(con);
            con->ForceClose();
        });
        //connection->EnableCheckIdleTimeout(3);
        list.push_back(connection);
        loop->AddEvent(connection);
        });
    acceptor->Start();
    while (1)
    {
        std::this_thread::sleep_for(std::chrono::microseconds(100));
    }
    
    }

    
    
}