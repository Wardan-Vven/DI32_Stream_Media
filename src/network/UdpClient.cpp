#include"UdpClient.h"
#include"network/net/UdpSocket.h"
#include"network/base/Network.h"
#include"network/base/SocketOpt.h"

using namespace tmms::network;
UdpClient::UdpClient(EventLoop *loop,const InetAddress &server)
:UdpSocket(loop,-1,InetAddress(),server),server_addr_(server)
{

}
UdpClient::~UdpClient()
{

}
void UdpClient::Connect()
{
loop_->RunInLoop([this]()
{
 ConnectInLoop();
});
}
void UdpClient::SetConnectionCallback(const ConnectionCallback &cb)
{
   connected_cb_=cb;
}
void UdpClient::SetConnectionCallback(ConnectionCallback &&cb)
{
    connected_cb_=std::move(cb);
}
void UdpClient::ConnectInLoop()
{
    loop_->IsInLoopThread();
    fd_=SocketOpt::CreatNonblockingUdpSocket(AF_INET);
    if(fd_<0)
    {
        NETWORK_ERROR<<"Creat udp fd failed.error:"<<errno;
        OnClose();
        return;
    }
    connected_=true;
    loop_->AddEvent(std::dynamic_pointer_cast<UdpClient>(shared_from_this()));
}
void UdpClient::Send(std::list<BufferNodePtr>&list)
{

}
void UdpClient::Send(const char* buf,size_t size)
{
    
}
void UdpClient::OnClose()
{

}