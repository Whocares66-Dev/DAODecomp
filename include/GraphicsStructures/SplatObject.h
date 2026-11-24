#pragma once

#include "GraphicsStructures/VertexElement.h"
#include "GraphicsStructures/Array.h"

namespace GraphicsStructures {
class SplatObjectVertexPool;
class SplatObject {
public:
    SplatObject(int,unsigned int,unsigned int,unsigned int,void*);
    void* materialInstance;
    void* unk4;
    SplatObjectVertexPool* vertexPool;
    Array<int> arr;  // element type not yet known
    int colourMultiplier[4];
};
}
