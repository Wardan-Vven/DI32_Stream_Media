#pragma once
#include<string>
#include<memory>
#include<mutex>
namespace tmms
{
    namespace base
    {
        enum RotateType
        {
            kRotateNone,
            kRotateMinute,
            kRotateHour,
            kRotateDay,
        };
        class FileLog
        {
            public:
                FileLog()=default;
                ~FileLog()=default;

                bool Open(const std::string &fliepath);
                size_t WriteLog(const std::string &msg);
                void SetRotate(RotateType type);
                void Rotate(const std::string &file);
                RotateType GetRotateType()const;
                int64_t FileSize()const;
                std::string FilePath()const;
            private:
                std::mutex lock_;
                int fd_{-1};
                std::string file_path_;
                RotateType rotate_type_{kRotateNone};
        };
        using FileLogPtr=std::shared_ptr<FileLog>;
    }
}