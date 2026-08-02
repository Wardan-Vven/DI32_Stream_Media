#include"StringUtils.h"
#include<string>
using namespace tmms::base;
bool StringUtils::Startswith(const std::string &s,const std::string &sub)
{
    if(sub.empty())
    {
        return true;
    }
    if(s.empty())
    {
        return false;
    }
    auto slen=sub.size();
    auto len=s.size();
    if(len<slen)
        return false;
    return s.compare(0,slen,sub);
}
bool  StringUtils::Endswith(const std::string &s,const std::string &sub)
{
    if(sub.empty())
    {
        return true;
    }
    if(s.empty())
    {
        return false;
    }
    auto slen=sub.size();
    auto len=s.size();
    if(len<slen)
        return false;
    return s.compare(len-slen,slen,sub);
}
std::string  StringUtils::FilePath(const std::string &path)//获取文件的目录
{
    auto pos=path.find_last_of("/\\");
    if(pos!=std::string::npos)
    {
        return path.substr(0,pos+1);
    }
    else
    {
        return "./";
    }
}
std::string  StringUtils::FileNameExt(const std::string &path)//获取文件名加文件后缀
{
     auto pos=path.find_last_of("/\\");
    if(pos!=std::string::npos)
    {
        if(pos+1<path.size())
        {
            return path.substr(pos+1,std::string::npos);
        }
    }
    return path;
}
std::string  StringUtils::FileName(const std::string &path)
{
    std::string file_name=FileNameExt(path);
    auto pos=file_name.find_last_of(".");
    if(pos!=std::string::npos)
    {
       if(pos!=1)
        {
            return file_name.substr(0,pos);
        }
    }
    return file_name;
}
std::string  StringUtils::Extension(const std::string &path)
{
     std::string file_name=FileNameExt(path);
    auto pos=file_name.find_last_of(".");
    if(pos!=std::string::npos&&pos+1<file_name.size())
    {
       if(pos!=1)
        {
            return file_name.substr(pos,std::string::npos);
        }
    }
    return std::string();
}
std::vector<std::string>  StringUtils::SplitString(const std::string &s,const std::string &delimiter)
{
    if(delimiter.empty())
    {
        return std::vector<std::string>{};
    }
    std::vector<std::string> result;
    size_t last=0;
    size_t next=0;
    while((next=s.find(delimiter,last))!=std::string::npos)
    {
        if(next>last)
        {
            result.push_back(s.substr(last,next-last));
        }
        last=next+delimiter.size();
    }
    if(last<s.size())
    {
        result.push_back(s.substr(last,std::string::npos));
    }
    return result;
}