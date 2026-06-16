#pragma once
#include <iostream>

inline int g_run = 0;
inline int g_failed = 0;

#define CHECK(cond)                                                                                         \
    do                                                                                                      \
    {                                                                                                       \
        ++g_run;                                                                                            \
        if (!(cond))                                                                                        \
        {                                                                                                   \
            ++g_failed;                                                                                     \
            std::cout << "FAIL: " << #cond << " (" << __FILE__ << ":" << __LINE__ << ")" << std::endl;      \
        }                                                                                                   \
    }                                                                                                       \
    while (0)                                                                                               \

inline int test_summary()
{
    std::cout << (g_run - g_failed) << "/" << g_run << " checks passed" << std::endl;
    return g_failed == 0 ? 0 : 1;
}