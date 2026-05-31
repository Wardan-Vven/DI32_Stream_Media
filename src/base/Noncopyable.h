#pragma once
 namespace tmms
 {
    namespace base
    {
        class Noncopyable
        {
            protected:
                Noncopyable(){}
                ~Noncopyable(){}
                Noncopyable(const Noncopyable&)=delete;
                Noncopyable &operator=(const Noncopyable&)=delete;
                
        };
    }
 }