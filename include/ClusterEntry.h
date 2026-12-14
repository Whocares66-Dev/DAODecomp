#pragma once
#include "FixedArray.h"

class ClusterEntry
{
  public:
    unsigned int memberCount;
    unsigned int friendlyCount;
    FixedArray<unsigned int> members;        // +0x08
    FixedArray<unsigned char> friendlyFlags; // +0x10, its constructor 0x0057CBE0, resized at 0x00671D2F
    FixedArray<float> distances;             // +0x18, resized at 0x00671D37

    ClusterEntry();  // 0x00669DE0
    ~ClusterEntry(); // 0x00669E60
};
