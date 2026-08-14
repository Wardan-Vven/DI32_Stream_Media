#include"EventLoopThread.h"
using namespace tmms::network;
EventLoopThread::EventLoopThread()
:thread_([this]()
{
    StartLoop();
})
{

}

EventLoopThread::~EventLoopThread()
{
    Run();
    if(loop_)
    {
        loop_->Quit();
    }
    if(thread_.joinable())
    {
        thread_.join();
    }
}

void EventLoopThread::Run()
{

}

EventLoop* EventLoopThread::Loop()const
{

}
void EventLoopThread::StartLoop()
{

}