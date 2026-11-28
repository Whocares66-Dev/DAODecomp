#pragma once
#include "FixedArray.h"
#include "GraphicsStructures/ByteBuffer.h"

class ClusterEntry
{
  public:
    int unk0;
    int unk4;
    FixedArray<unsigned int> arr8;
    GraphicsStructures::ByteBuffer buf10;
    FixedArray<unsigned int> arr18;

    ClusterEntry();
    ~ClusterEntry();
};
