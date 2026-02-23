#pragma once
#include <iostream>
#include <list>
#include <vector>
#include <fstream>
#include <string>
#include <cstdint>
#include <sys/stat.h>
#include <memory>
#include <utility>

class TSBException
{
protected:
    std::string msg;
public:
    TSBException(std::string s):msg(s) {}
    std::string what() {return msg;}
};