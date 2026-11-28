#pragma once

#include <string.h>

class DoubleArray
{
  public:
    void Resize(unsigned int count);
    double *data;       // +0x0
    unsigned int count; // +0x4 own, 1 files
};
