#include"network/base/InetAddress.h"
#include"network/base/SocketOpt.h"
#include<iostream>




using namespace tmms::network;
void TestClient()
{
   int sock=SocketOpt::CreatNonblockingTcpSocket(AF_INET);
    if(sock<0)
    {
        std::cerr<<"socket failed.sock:"<<sock<<"error:"<<errno<<std::endl;
        return;
    }
    InetAddress server("192.168.1.4:34444");
    SocketOpt opt(sock);
    opt.SetNonBlocking(false);
    
    int ret=opt.Connect(server);
    std::cout<<"connect ret:"<<ret<<"    "<<"errorno"<<errno<<std::endl
            <<"local:"<<opt.GetLocalAddr()->ToIpPort()<<std::endl
            <<"peer:"<<opt.GetPeerAddr()->ToIpPort()<<"    "<<errno<<std::endl;
}
void TestServer()
{
      int sock=SocketOpt::CreatNonblockingTcpSocket(AF_INET);
    if(sock<0)
    {
        std::cerr<<"socket failed.sock:"<<sock<<"error:"<<errno<<std::endl;
        return;
    }
    InetAddress server("192.168.1.4:34444");
    InetAddress client;
    SocketOpt opt(sock);
    opt.SetNonBlocking(false);
    opt.BindAddress(server);
    opt.Listen();
    auto ns=opt.Accept((&client));
    std::cout<<"local:"<<opt.GetLocalAddr()->ToIpPort()<<std::endl
            <<"peer:"<<client.ToIpPort()<<std::endl;

}
int main()
{
 TestServer();
}