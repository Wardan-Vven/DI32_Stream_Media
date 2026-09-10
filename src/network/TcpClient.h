#pragma once
#include"network/base/InetAddress.h"
#include"network/net/TcpConnection.h"
#include"network/net/EventLoop.h"
#include<functional>
namespace tmms
{
    namespace network
    {
        class TcpClient
        :public TcpConnection
        {
        public:
            TcpClient(EventLoop *loop,InetAddress &server);
            virtual ~TcpClient();
        }
    }
}