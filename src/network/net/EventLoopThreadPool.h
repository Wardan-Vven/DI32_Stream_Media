#pragma once
#include"base/Noncopyable.h"
#include"EventLoop.h"
#include"EventLoopThread.h"

#include<unistd.h>
#include<vector>
#include<atomic>
namespace tmms
{
    namespace network
    {
        using EventLoopThreadPtr=std::shared_ptr<EventLoopThread>;
        class EventLoopThreadPool
        :public base::Noncopyable
        {
            public:
                EventLoopThreadPool(int thread_num,int start=0,int cpu=4);
                ~EventLoopThreadPool();
                
                std::vector<EventLoop*>GetLoops()const;
                EventLoop* GetNextLoop();
                size_t Size();
                void Start();
            private:
            std::vector<EventLoopThreadPtr> threads_;
            std::atomic_int32_t loop_index_{0};
        };
    }
}