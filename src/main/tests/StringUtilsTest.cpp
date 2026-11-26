#include"base/StringUtils.h"
#include<string>
#include<iostream>
#include<vector>
void StringTest()
{
    std::string str1=";;;;;;;;;";
    char de=';';
    std::vector<std::string> re=tmms::base::StringUtils::SplitStringFSM(str1,de);
    for(auto iter:re)
    {
        std::cout<<iter<<std::endl;
    }
}
