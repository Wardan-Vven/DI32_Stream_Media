#pragma once 
#include"Connection.h"
#include"network/base/InetAddress.h"

#include<functional>
#include<memory>

namespace tmms
{
    namespace network
    {
        class TcpConnection;
        using TcpConnectionPtr=std::shared_ptr<TcpConnection>;
        using CloseConnectionCallback=std::function<void(const TcpConnectionPtr&)>;
        class TcpConnection:public Connection
        {
            public:
                TcpConnection(EventLoop *loop,
                            int sockfd,
                            const InetAddress &localAddr,
                            const InetAddress &PeerAddr);
                ~TcpConnection();
                void SetCloseCallback(CloseConnectionCallback cb);
                void OnClose()override;
                void ForceClose()override;
            private:
                bool closed_{false};
                CloseConnectionCallback close_cb_;

        };
    }
}