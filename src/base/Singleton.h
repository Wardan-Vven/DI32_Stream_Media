#pragma once
#include "Singleton.h"
#include "Noncopyable.h"
#include<string>
#include<pthread.h>
namespace tmms
{
    namespace base
    {
        template<typename T>
        class Singleton:public Noncopyable
        {
            public:
                static T*& Instance()
                {
                    pthread_once(&pone_,&Singleton::init);
                    return value_;
                }
                Singleton()=default;
                ~Singleton()=default;
            private:
                static void init()
                 {
                    if(!value_)
                    {
                        value_=new T();
                    }
                }
                static pthread_once_t pone_;
                static T *value_;
               
        };
        template<typename T>
        pthread_once_t Singleton<T>::pone_=PTHREAD_ONCE_INIT;
        template<typename T>
        T *Singleton<T>::value_=nullptr;
    }
}