#include "TTime.h"
#include "Task.h"
using namespace tmms::base;
 Task::Task(const TaskCallback &cb,int64_t interval)
 :interval_(interval),when_(TTime::NowMS()+interval),cb_(cb)
 {

 }
 Task::Task(const TaskCallback &&cb,int64_t interval)
 :interval_(interval),when_(TTime::NowMS()+interval),cb_(std::move(cb))
 {

 }
 void Task::Run()
 {
    if(cb_)
    {
        cb_(shared_from_this());   //当在外部创建匿名函数表达式的时候就会传入自身做参数
    }
 }
 void Task::Restart()
 {
    when_=interval_+TTime::NowMS(); 
 }