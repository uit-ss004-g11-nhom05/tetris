#pragma once

#include <iostream>

inline int failed = 0;

// sai thì in số dòng và biểu thức, rồi đếm lỗi.
#define CHECK(cond) \
    if (!(cond)) { ++failed; std::cout << "FAIL " << __FILE__ << ":" << __LINE__ << ": " #cond "\n"; }

#define CHECK_FALSE(cond) CHECK(!(cond))
