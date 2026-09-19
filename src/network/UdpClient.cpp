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
void UdpClient::SetConnectedCallback(const ConnectionCallback &cb)
{
   connected_cb_=cb;
}
void UdpClient::SetConnectedCallback(ConnectionCallback &&cb)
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
    SocketOpt opt(fd_);
    opt.Connect(server_addr_);
    server_addr_.GetSockAddr((struct sockaddr*)&sock_addr_);
    if(connected_cb_)
    {
        connected_cb_(std::dynamic_pointer_cast<UdpSocket>(shared_from_this()),true);
    }
}
void UdpClient::Send(std::list<BufferNodePtr>&list)
{
    
}
void UdpClient::Send(const char* buf,size_t size)
{
    UdpSocket::Send(buf,size,(struct sockaddr*)&sock_addr_,sock_len_);
}
void UdpClient::OnClose()
{
    if(connected_)
    {
        loop_->DelEvent(std::dynamic_pointer_cast<UdpClient>(shared_from_this()));
        connected_=false;
        UdpSocket::OnClose();
    }
}