#include
using namespace tmms::base;
 Task::Task(const TaskCallback &cb,int64_t interval)
 :interval(interval),when_(TTime::NowMS()+interval)
 {

 }
 Task::Task(const TaskCallback &&cb,int64_t interval)
 :interval(interval),when_(TTime::NowMS()+interval),cb_(std::move(cb))
 {

 }
 void Task::Run()
 {
    if(cb_)
    {
        cb_();
    }
 }
 void Task::Restart()
 {

 }