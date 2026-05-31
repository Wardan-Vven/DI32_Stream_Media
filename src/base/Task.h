#pragra once
#include<cstdint>//int64_t
#include<funcional>
#include<merory>//智能指针
namespace tmms
{
    using Task
    namespace base
    {
        class Task;
        using TaskPtr=std::share_ptr<Task>;
        using TaskCallback=std::funcion<void (const TaskPtr &)>;
        class Task:public std::enable_share_form_this<Task>
        {
        public:
            Task(const TaskCallback &cb,int64_t interval);
            Task(const TaskCallback &&cb,int64_t interval);
            void Run();
            void Restart();
        private:
            int64_t interval;
            int64_t when_{0};
            TaskCallback cb_;
        }
    }
}