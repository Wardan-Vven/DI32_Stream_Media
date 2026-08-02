#include"Config.h"
#include"LogStream.h"
#include"FileMgr.h"
#include<Task.h>
#include"TaskMgr.h"

#include<stdio.h>
#include<iostream>
#include<thread>
#include<chrono>

using namespace tmms::base;
int main(int agrc,char* argv[])
{
    if(!sConfigMgr->LoadConfig("../config/config.json"))
    {
        std::cerr<<"Load config file failed."<<std::endl;
        return -1;
    }
    ConfigPtr config=sConfigMgr->GetConfig();
    LogInfoPtr log_info=config->GetLoginfo(); 
    std::cout<<"log level:"<<log_info->level <<
    "path:"<<log_info->path<<
    "name:"<<log_info->name<<std::endl;
    FileLogPtr log=sFileMgr->GetFileLog(log_info->path+log_info->name);
    if(!log)
    {
        std::cerr<<"log can't open.exit";
        return -1;
    }
    log->SetRotate(log_info->rotate_type);
    g_logger=new Logger(log);
    g_logger->SetLogLevel(log_info->level);

    TaskPtr task4=std::make_shared<Task>([](const TaskPtr &task)
    {
    sFileMgr->OnCheck();
    task->Restart();
    },1000);
    sTaskMgr->Add(task4);
    while(true)
    {
        sTaskMgr->OnWork();
        std::this_thread::sleep_for(std::chrono::milliseconds(500));
    }
    return 0;
}
