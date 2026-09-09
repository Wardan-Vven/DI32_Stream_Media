#include<unistd.h>

#include "Event.h"
#include "EventLoop.h"
using namespace tmms::network;

Event::Event(EventLoop *loop)
:loop_(loop)
{

}

Event::Event(EventLoop *loop,int fd)
:loop_(loop),fd_(fd)
{

}

Event::~Event()
{
    Close();
}
void Event::Close()
{
     if(fd_>0)
    {
        ::close(fd_);
        fd_=-1;
    }
}
bool Event::EnableWriting(bool enbale)
{
 return loop_->EnableEventWriting(shared_from_this(),enbale);

}
bool Event::EnableReading(bool enbale)
{
return loop_->EnableEventReading(shared_from_this(),enbale);


}

int Event::Fd()const
{
return fd_;
}
