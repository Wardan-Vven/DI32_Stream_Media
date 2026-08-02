#pragma once
#include"Logger.h"
#include<sstream>
namespace tmms
{
    namespace base
    {
      
        class LogStream
        {
            public:
                LogStream(Logger *logger,const char *file,int line,LogLevel L,const char *func=nullptr);
                ~LogStream();
                template<typename T>
                LogStream& operator<<(const T &value)
                {
                    stream_<<value;
                    return *this;
                }
            private:
                std::ostringstream stream_;
                Logger *logger_{nullptr};
        };
       extern Logger *g_logger;
    }
}
#define LOG_TRACE  \
     if(g_logger&&tmms::base::g_logger->GetLogLevel()<=kTrace) \
        tmms::base::LogStream(tmms::base::g_logger,__FILE__,__LINE__,tmms::base::kTrace,__func__)
#define LOG_DEBUG  \
     if(g_logger&&tmms::base::g_logger->GetLogLevel()<=kDebug) \
        tmms::base::LogStream(tmms::base::g_logger,__FILE__,__LINE__,tmms::base::kDebug,__func__)
#define LOG_INFO  \
     if(g_logger&&tmms::base::g_logger->GetLogLevel()<=kInfo) \
        tmms::base::LogStream(tmms::base::g_logger,__FILE__,__LINE__,tmms::base::kInfo)
#define LOG_WARN  \
        tmms::base::LogStream(tmms::base::g_logger,__FILE__,__LINE__,tmms::base::kWarn)
#define LOG_ERROR  \
        tmms::base::LogStream(tmms::base::g_logger,__FILE__,__LINE__,tmms::base::kError)
