#include"network/net/Acceptor.h"
#include"network/net/Event.h"
#include"network/net/EventLoop.h"
#include"network/net/EventLoopThread.h"
#include"network/net/TcpConnection.h"
#include"TcpClient.h"
#include"network/base/Network.h"
#include<iostream>

const char *http_response="HTTP/1.0 200 OK\r\nServer:ttm\r\nCotent-Type:text\r\nContent-Length:0\r\n\r\n";
const char *http_request="GET / HTTP/1.0\r\n host:192.168.31.176\r\nAccept:*/*\r\nCotent-Type:text/html\r\nContent-Length:0\r\n\r\n";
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
        std::shared_ptr<TcpClient> client=std::make_shared<TcpClient>(loop,server);
        client->SetRecvMsgCallback([](const TcpConnectionPtr&con,MsgBuffer &buf)
        {
            std::cout<<"host"<<con->PeerAddr().ToIpPort()<<"msg"<<buf.peek()<<std::endl;
            buf.retrieveAll();
        });

        client->SetCloseCallback([](const TcpConnectionPtr &con)
        {
            if(con)
            {
                std::cout<<"host:"<<con->PeerAddr().ToIpPort()<<"closed:"<<std::endl;
                NETWORK_TRACE<<"CLOSE CALLBACK";
            }
        });
        client->SetWriteCompleteCallback([](const TcpConnectionPtr &con)
        {
            if(con)
            {
                std::cout<<"host:"<<con->PeerAddr().ToIpPort()<<"write complete"<<::std::endl;
            }
        });
        client->SetConnectCallback([](const TcpConnectionPtr&con,bool connected)
        {
            if(connected)
            {
                auto size=strlen(http_request);
                con->Send((const char*)&size,sizeof(size));
                con->Send(http_request,strlen(http_request));
            }
        });

        client->Connect();
    while (1)
    {
        std::this_thread::sleep_for(std::chrono::microseconds(1000));
    }
    }
}