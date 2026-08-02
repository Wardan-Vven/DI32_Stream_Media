#include"LogStream.h"
#include"TTime.h"
#include"Logger.h"
#include<string.h>
#include<iostream>
#include<unistd.h>
#include<sys/syscall.h>
namespace tmms::base{Logger *g_logger=nullptr;};
using namespace tmms::base;
static thread_local pid_t thread_id=0;
const char *log_string[]={
    "TRACE",
    "DEBUG",
    "INFO",
    "WARN",
    "ERROR"
};
LogStream::LogStream(Logger *logger,const char *file,int line,LogLevel L,const char *func)
:logger_(logger)
{
    const char *file_name=strrchr(file,'/');
    if(file_name)
    {
        file_name=file_name+1;
    }
    else
    {
        file_name=file;
    }
    stream_<<TTime::ISOTime();
    if(thread_id==0)
    {
        thread_id=static_cast<pid_t>(::syscall(SYS_gettid));
    }
    stream_<<thread_id;
    stream_<<log_string[L];
    stream_<<'['<<file_name<<':'<<line<<']';
    if(func)
    {
        stream_<<'['<<func<<']';
    }
}

LogStream::~LogStream()
{
    stream_<<"\n";
    if(logger_)
    {
        logger_->Write(stream_.str());
      
    }
    else
    {
       std::cout<<stream_.str();
    }
}



