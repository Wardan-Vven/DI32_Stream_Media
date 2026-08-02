#include"FileLog.h"

#include<iostream>
#include<fcntl.h>
#include<unistd.h>
#include<sys/stat.h>
#include<sys/types.h>
using namespace tmms::base;
 bool tmms::base::FileLog::Open(const std::string &fliepath)
 {
    this->file_path_=fliepath;
    int fd=::open(this->file_path_.c_str(),O_CREAT|O_APPEND|O_WRONLY,DEFFILEMODE);
    if(fd<0)
    {
        std::cout<<"open file log error.path:"<<file_path_<<std::endl;
        return false;
    }
    this->fd_=fd;
    return true;
 }
 
size_t tmms::base::FileLog::WriteLog(const std::string &msg)
{
    std::lock_guard<std::mutex>lk(lock_);
    int fd=(fd_==-1?1:fd_);
    return ::write(fd,msg.data(),msg.size());
}

void tmms::base::FileLog::SetRotate(RotateType type)
{
    this->rotate_type_=type;
}

void tmms::base::FileLog::Rotate(const std::string &file)
{
    if(file_path_.empty())
        return;
    std::lock_guard<std::mutex>lk(lock_);
    int ret=::rename(file_path_.c_str(),file.c_str());
    if(ret!=0)
    {
        std::cerr<<"Rename fail. old:"<<file_path_<<"new:"<<file<<std::endl;
        return;
    }
    int fd=open(file_path_.c_str(),O_CREAT|O_APPEND|O_WRONLY,DEFFILEMODE);
    if(fd<0)
    {
          std::cerr << "Open failed after rotate: "<< std::endl;
          return;
    }
    if(fd!=fd_)
    {
        ::dup2(fd,fd_);
        close(fd);
    }
    else
    {
        close(fd);
    }
    
}
RotateType tmms::base::FileLog::GetRotateType()const
{
    return this->rotate_type_;
}
int64_t tmms::base::FileLog::FileSize()const
{
    return ::lseek(this->fd_,0,SEEK_END);
}
std::string tmms::base::FileLog::FilePath()const
{
    return this->file_path_;
}