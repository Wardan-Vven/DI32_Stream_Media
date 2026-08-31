#include"Acceptor.h"
#include"Event.h"
#include"EventLoop.h"
#include"network/base/InetAddress.h"
#include"base/Network.h"

#include<memory>

using namespace tmms::network;

Acceptor::Acceptor(EventLoop *loop,const InetAddress &addr)
:Event(loop),addr_(addr)
{

}

Acceptor::~Acceptor()
{
    Stop();
    if(socket_opt_)
    {
        delete socket_opt_;
        socket_opt_=nullptr;
    }
}

void Acceptor::SetAcceptCallback(const AcceptCallback &cb)
{
    accept_cb_=cb;
}

void Acceptor::SetAcceptCallback(AcceptCallback &&cb)
{
    accept_cb_=std::move(cb);
}

void Acceptor::Open()
{
    if(fd_>0)
    {
        close(fd_);
        fd_=0;
    }
    if(addr_.IsIpv6())
    {
        fd_=SocketOpt::CreatNonblockingTcpSocket(AF_INET6);
    }
    else
    {
        fd_=SocketOpt::CreatNonblockingTcpSocket(AF_INET);
    }
    if(fd_<0)
    {
        NETWORK_ERROR<<"Socket failed.error:"<<errno;
        exit(-1);
    }
    if(socket_opt_)
    {
        delete socket_opt_;
        socket_opt_=nullptr;
    }
    loop_->AddEvent(std::dynamic_pointer_cast<Acceptor>(shared_from_this()));
    socket_opt_=new SocketOpt(fd_);
    socket_opt_->SetReusePort(true);
    socket_opt_->SetReuserAddr(true);
    socket_opt_->BindAddress(addr_);
    socket_opt_->Listen();

}

void Acceptor::Start()
{
    loop_->RunInLoop([this]()
{
    Open();
});
}

void Acceptor::Stop()
{
    loop_->DelEvent(std::dynamic_pointer_cast<Acceptor>(shared_from_this()));
}

void Acceptor::OnRead()
{
    if(!socket_opt_)
    {
        return;
    }
    while(true)
    {
        InetAddress addr;
        auto sock=socket_opt_->Accept(&addr);
        if(sock>0)
        {
            if(accept_cb_)
            {
                accept_cb_(sock,addr);
            }
        }
        else
        {
            if(errno!=EINTR&&errno!=EAGAIN)
            {
                NETWORK_ERROR<<"acceptor error.errorno:"<<errno;
                OnClose();
            }
            break;
        }
    }
}

void Acceptor::OnError(const std::string &msg)
{
   NETWORK_ERROR<<"acceptor error."<<msg;
    OnClose();
}

void Acceptor::OnClose()
{
    Stop();
    Open();
}

