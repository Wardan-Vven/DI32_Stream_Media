file(GLOB DIR_LIB_SRCS "*.cpp")   # 或者手动列出源文件
add_library(base ${DIR_LIB_SRCS})
target_include_directories(base PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})