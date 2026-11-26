#pragma once
#include<string>
#include<vector>
namespace tmms
{
    namespace base
    {
        class StringUtils
        {
            public:
                static bool Startswith(const std::string &s,const std::string &sub);
                static bool Endswith(const std::string &s,const std::string &sub);
                static std::string FilePath(const std::string &path);//获取文件的目录
                static std::string FileNameExt(const std::string &path);//获取文件名加文件后缀
                static std::string FileName(const std::string &path);
                static std::string Extension(const std::string &path);
                static std::vector<std::string> SplitString(const std::string &s,const std::string &delimiter);
                static std::vector<std::string> SplitStringFSM(const std::string &s,const char &delimiter);



        };
    }
}