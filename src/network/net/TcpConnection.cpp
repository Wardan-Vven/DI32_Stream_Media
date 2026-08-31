#include"TcpConnection.h"
using namespace tmms::network;
TcpConnection::TcpConnection(EventLoop *loop,
                    int sockfd,
                    const InetAddress &localAddr,
                    const InetAddress &PeerAddr)
:Connection(loop,sockfd,localAddr,PeerAddr)
{

}
TcpConnection::~TcpConnection()
{

}

void TcpConnection::OnClose()
{
    loop_->AsserInLoopThread();
    if(!closed_)
    {
        
    }
}

void ForceClose()
{

}