#include"network/net/Acceptor.h"
#include"network/net/Event.h"
#include"network/net/EventLoop.h"
#include"network/net/EventLoopThread.h"
#include"network/net/TcpConnection.h"
#include"TcpServer.h"

#include<iostream>

const char *http_response="HTTP/1.0 200 OK\r\nServer:ttm\r\nCotent-Type:text/html\r\nContent-Length:0\r\n\r\n";
using namespace tmms::network;

EventLoopThread eventloopthread;
std::thread th;

int main(int argc,char** argv)
{
    eventloopthread.Run();
    EventLoop* loop=eventloopthread.Loop();
    if(loop)
    {
        std::vector<TcpConnectionPtr> list;
        InetAddress listen("192.168.31.176:34444");
        std::shared_ptr<TcpServer> server=std::make_shared<TcpServer>(loop,listen);
        server->SetMessageCallback([](const TcpConnectionPtr&con,MsgBuffer &buf)
        {
            std::cout<<"host:"<<con->PeerAddr().ToIpPort()<<"msg:"<<buf.peek()<<std::endl;
            buf.retrieveAll();
            con->Send(http_response,strlen(http_response));
        });
        server->SetNewConnectionCallback([&loop](const TcpConnectionPtr& con)
        {
            con->SetWriteCompleteCallback([&loop](const TcpConnectionPtr& con)
            {
                std::cout<<"write complete host:"<<con->PeerAddr().ToIpPort()<<std::endl;
                con->ForceClose();
            });
        });
        server->Start();
    while (1)
    {
        std::this_thread::sleep_for(std::chrono::microseconds(100));
    }
    
    }

    
    
}