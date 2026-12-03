#pragma once
#include "FixedArray.h"
#include "GraphicsStructures/ByteBuffer.h"

class ClusterEntry
{
  public:
    unsigned int memberCount;
    unsigned int friendlyCount;
    FixedArray<unsigned int> arr8;
    GraphicsStructures::ByteBuffer buf10;
    FixedArray<float> arr18; // +0x18, resized at 0x00671D37

    ClusterEntry();  // 0x00669DE0
    ~ClusterEntry(); // 0x00669E60
};
