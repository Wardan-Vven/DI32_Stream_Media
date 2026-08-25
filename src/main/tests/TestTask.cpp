#include"network/net/EventLoop.h"
#include"network/net/EventLoopThread.h"
#include"network/net/PipeEvent.h"
#include"TTime.h"
#include"network/net/EventLoopThreadPool.h"

#include<thread>
#include<iostream>
using namespace tmms::network;
EventLoopThread evnetloop_thread;
std::thread th;
void TestEventLoopThread()
{
    evnetloop_thread.Run();
    EventLoop *loop=evnetloop_thread.Loop();
    if(loop)
    {
        std::cout<<"loop:"<<loop<<std::endl;
        PipeEventPtr pipe=std::make_shared<PipeEvent>(loop);
        loop->AddEvent(pipe);
        int64_t test =12345;
        pipe->Write((const char*)&test,sizeof(test));
        th=std::thread([&pipe]()
        {
           
            while (1)
            {
                int64_t now=tmms::base::TTime::NowMS();
                pipe->Write((const char*)&now,sizeof(now));
                std::this_thread::sleep_for(std::chrono::seconds(1));
            }
            
        });
        while(1)
        {
          std::this_thread::sleep_for(std::chrono::milliseconds(50));  
        }
    }
}
void TestEventLoopThreadPool()
{
    EventLoopThreadPool pool(2,0,2);
    pool.Start();
    // std::cout<<"thread id:"<<std::this_thread::get_id()<<std::endl;
    // std::vector<EventLoop*> list=pool.GetLoops();
    // for(auto &e:list)
    // {
    //    e->RunInLoop([&e]()
    //     {
    //         std::cout<<"loop:"<<e<<"thread id:"<<std::this_thread::get_id()<<std::endl;
    //     }
    //     );
    // }
    EventLoop* loop=pool.GetNextLoop();
    std::cout<<"loop:"<<loop<<std::endl;
    loop->RunAfter(1,[]()
    {
    std::cout<<"run after 1s now"<<tmms::base::TTime::Now()<<std::endl;
    });

     loop->RunAfter(5,[]()
    {
    std::cout<<"run after 5s now"<<tmms::base::TTime::Now()<<std::endl;
    });

     loop->RunEvery(1,[]()
    {
    std::cout<<"run every 1s now"<<tmms::base::TTime::Now()<<std::endl;
    });

      loop->RunEvery(5,[]()
    {
    std::cout<<"run every 5s now"<<tmms::base::TTime::Now()<<std::endl;
    });

}
int main(int agrc,char** argv)
{
    TestEventLoopThreadPool();
    while(1)
    {
        std::this_thread::sleep_for(std::chrono::seconds(1));
        std::cout<<"active!!"<<std::endl;
    }
}