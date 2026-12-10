#ifndef ___ENTITY_HPP___
#define ___ENTITY_HPP___

#include <iostream>
#include <cstdio>

#if defined(_WIN32)
    #define EXPORT __declspec(dllexport)
#else
    #define EXPORT __attribute__((visibility("default")))
#endif

extern "C" EXPORT void HelloTest()
{
    std::cout << "Hello Test" << std::endl;
}


#endif
