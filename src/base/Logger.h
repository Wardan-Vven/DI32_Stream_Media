#pragma once
#include"Noncopyable.h"
#include"FileLog.h"
#include<string>
namespace tmms
{
    namespace base
    {
        enum LogLevel
        {
            kTrace,
            kDebug,
            kInfo,
            kWarn,
            kError,
            kMaxNumOfLogLevel,
        };
        class Logger:public Noncopyable
        {
            public:
                Logger(const FileLogPtr &log);
                ~Logger()=default;
                void SetLogLevel(const LogLevel &level);
                LogLevel GetLogLevel() const;
                void Write(const std::string &msg);
            private:
                LogLevel level_{kDebug};
                FileLogPtr log_;

        };
    }

}