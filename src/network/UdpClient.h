#pragma once
#include"network/net/UdpSocket.h"
#include<functional>
namespace tmms
{
    namespace network
    {
        using ConnectionCallback=std::function<void(const UdpSocket&,bool)>;
        class UdpClient:public UdpSocket
        {
        public:
            
            UdpClient(EventLoop *loop,const InetAddress &server);
            virtual ~UdpClient();
            
            
            void Connect();
            void SetConnectionCallback(const ConnectionCallback &cb);
            void SetConnectionCallback(ConnectionCallback &&cb);
            void ConnectInLoop();
            void Send(std::list<BufferNodePtr>&list);
            void Send(const char* buf,size_t size);
            void OnClose()override;
        private:
            bool connected_{false};
            InetAddress server_addr_;
            ConnectionCallback connected_cb_;
        
        };
    }
}