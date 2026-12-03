#pragma once
#include <vector>
#include "Math/VectorUA4f.h"

class Vec4Vector : public std::vector<Math::VectorUA4f>
{
  public:
    void Reserve(unsigned int n); // 0x00A5FFE0
};
