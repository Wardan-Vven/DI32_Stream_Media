#include"TestContext.h"
#include<iostream>

using namespace tmms::network;
TestContext::TestContext(const TcpConnectionPtr &con)
:connection_(con)
{

}
int TestContext::ParseMessage(MsgBuffer &buf)
{
    while (buf.readableBytes()>0)
    {
        if(state_==kTestContextHeader)
        {
            if(buf.readableBytes()>=4)
            {
                 message_lenth_=buf.readInt32();
                 std::cout<<"message_lenth_:"<<message_lenth_<<std::endl;
            }
            else
            {
                return 1;
            }
        }
        else if(state_==kTestContextBody)
        {
            if(buf.readableBytes()>=message_lenth_)
            {
               std::string tmp;
               tmp.assign(buf.peek(),message_lenth_ );
               message_body_.append(tmp);
               buf.retrieve(message_lenth_);
               message_lenth_=0;
            }
            if(cb_)
            {
                cb_(connection_,message_body_);
                message_body_.clear();
            }
            state_=kTestContextHeader;
        }
    }
    
}
void TestContext::SetMessageCallback(const TestMessageCallback &cb)
{

}
void TestContext::SetMessageCallback(TestMessageCallback &&cb)
{

}