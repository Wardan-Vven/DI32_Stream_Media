// #include "Logger.h"
// #include"LogStream.h"
// #include"FileMgr.h"
// #include"TTime.h"
// #include"Task.h"
// #include"TaskMgr.h"

// #include<thread>
// #include<chrono>
// #include<iostream>
// using namespace tmms::base;

// void TestLog()
// {
//     std::thread t=std::thread([]()
// {
//     while (true)
//     {
//        LOG_INFO<<"LOG INFO NOW:"<<TTime::NowMS();
//        LOG_DEBUG<<"LOG DEBUG NOW:"<<TTime::NowMS();
//        std::this_thread::sleep_for(std::chrono::milliseconds(500));
//     }
// }); 
//  t.detach();
// }
// int main()
// {
//     FileLogPtr log=sFileMgr->GetFileLog("test.log");
//     log->SetRotate(kRotateMinute);
//     tmms::base::g_logger=new Logger(log);
//     tmms::base::g_logger->SetLogLevel(kTrace);
//     TaskPtr task4=std::make_shared<Task>([](const TaskPtr &task)
// {
//     sFileMgr->OnCheck();
//     task->Restart();
// },1000);
// sTaskMgr->Add(task4);
// TestLog();
// while(true)
// {
//     sTaskMgr->OnWork();
//     std::this_thread::sleep_for(std::chrono::milliseconds(500));
// }
// }