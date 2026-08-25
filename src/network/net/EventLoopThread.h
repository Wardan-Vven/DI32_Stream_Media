#pragma once
#include<thread>
#include<mutex>
#include<condition_variable>
#include<future>

#include"base/Noncopyable.h"
#include"EventLoop.h"

namespace tmms
{
    namespace network
    {
        class EventLoopThread
            :public tmms::base::Noncopyable
        {
            public:
                EventLoopThread();
                ~EventLoopThread();

                void Run();
                
                EventLoop* Loop()const;
                std::thread &thread();
            private:
                void StartLoop();
                EventLoop *loop_{nullptr};
                std::thread thread_;
                bool running_{false};
                std::mutex lock_;
                std::condition_variable condition_;
                std::once_flag once_;
                std::promise<int> promise_loop_;
        };
    }
}