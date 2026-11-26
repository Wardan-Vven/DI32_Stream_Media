add_library(network SHARED
    net/Event.cpp
    net/EventLoop.cpp
    net/EventLoopThread.cpp
    net/PipeEvent.cpp
    net/EventLoopThreadPool.cpp
    net/TimingWheel.cpp
    net/Acceptor.cpp

    base/InetAddress.cpp
    base/SocketOpt.cpp
    net/Connection.cpp
    net/TcpConnection.cpp
    base/MsgBuffer.cpp
    TcpClient.cpp
    Tcpserver.cpp
    DnsService.cpp
    net/UdpSocket.cpp
    UdpClient.cpp
    UdpServer.cpp
    TestContext.h
)
target_include_directories(network 
    PUBLIC 
    ${CMAKE_CURRENT_SOURCE_DIR})  
set_target_properties(base PROPERTIES POSITION_INDEPENDENT_CODE ON)
target_link_libraries(network PUBLIC base)
