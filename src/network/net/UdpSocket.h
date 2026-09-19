#pragma once
#include"network/base/InetAddress.h"
#include"network/base/MsgBuffer.h"
#include"EventLoop.h"
#include"Connection.h"

#include<list>
#include<memory>
#include<functional>

namespace tmms
{
    namespace network
    {
        class UdpSocket;
        struct UdpTimeoutEntry;
        struct UdpBufferNode:BufferNode
        {
            UdpBufferNode(void* buf,size_t s,struct sockaddr *saddr,socklen_t len)
            :BufferNode(buf,s),sokc_addr(saddr),sock_len(len)
            {}
            struct sockaddr *sokc_addr{nullptr};
            socklen_t sock_len{0};
        };

        using UdpBufferNodePtr=std::shared_ptr<UdpBufferNode>;
        using UdpSocketPtr=std::shared_ptr<UdpSocket>;
        using UdpSocketMessageCallback=std::function<void(const InetAddress &addr,MsgBuffer &buf)>;
        using UdpSocketWriteCompleteCallback=std::function<void(const UdpSocketPtr& )>;
        using UdpSocketCloseConnectionCallback=std::function<void(const UdpSocketPtr&)>;
        using UdpSocketTimeoutCallback=std::function<void(const UdpSocketPtr&)>;

        class UdpSocket
        :public Connection
        {
        public:
            UdpSocket(EventLoop *loop,
                    int socketfd,
                    const InetAddress &local,
                    const InetAddress &peer);
            ~UdpSocket();
            
            void SetCloseCallback(const UdpSocketCloseConnectionCallback &cb);
            void SetCloseCallback(UdpSocketCloseConnectionCallback &&cb);
            void SetRecvMsgCallback(const UdpSocketMessageCallback &cb);
            void SetRecvMsgCallback(UdpSocketMessageCallback &&cb);
            void SetWriteCompleteCallback(const UdpSocketWriteCompleteCallback &cb);
            void SetWriteCompleteCallback(UdpSocketWriteCompleteCallback &&cb);
            void SetTimeoutCallback(int timeout,const UdpSocketTimeoutCallback &cb);
            void SetTimeoutCallback(int timeout,UdpSocketTimeoutCallback &&cb);

            void OnTimeout();
            void OnError(const std::string &msg)override;
            void OnRead()override;
            void OnWrite()override;
            void OnClose()override;
            void ForceClose()override;

            void EnableCheckIdleTimeout(int32_t max_time);

            void Send(std::list<UdpBufferNodePtr>&list);
            void Send(const char *buf,size_t size,struct sockaddr *addr,socklen_t len);
           
        private:
            void ExtendLife();
            void SendInLoop(std::list<UdpBufferNodePtr>&list);
            void SendInLoop(const char *buf,size_t size,struct sockaddr *addr,socklen_t len);

            std::list<UdpBufferNodePtr>buffer_list_;
            bool closed_{false};
            int32_t max_idle_time_{30};
            std::weak_ptr<struct UdpTimeoutEntry> timeout_entry_;
            int32_t message_buffer_size_{66535};
            MsgBuffer message_buff_;
            
            UdpSocketMessageCallback message_cb_;
            UdpSocketWriteCompleteCallback write_complete_cb_;
            UdpSocketCloseConnectionCallback close_cb_;
        };
        struct UdpTimeoutEntry
        {
        public:
            UdpTimeoutEntry(const UdpSocketPtr& c)
            :conn(c)
            {

            }
            ~UdpTimeoutEntry()
            {
                auto c=conn.lock();
                if(c)
                {
                    c->OnTimeout();
                }
            }
            std::weak_ptr<UdpSocket> conn;

        };

    }
}