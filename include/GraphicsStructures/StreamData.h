#pragma once
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"

namespace GraphicsStructures
{
class StreamData
{
  public:
    int kind;
    int semantic;
    int elementType;
    int indexType;
    int count;
    int primitiveType;
    unsigned char instance;
    unsigned char looping;
    unsigned char pad1A[2];
    int frequency;
    ECBase::ECDynArray<unsigned short> indices;
    ECBase::ECDynArray<unsigned int> indices32;
    ECBase::ECDynArray<float> points;
    ECBase::ECString name50;
    StreamData();
    ~StreamData();
};
} // namespace GraphicsStructures
