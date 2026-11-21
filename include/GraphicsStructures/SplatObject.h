#pragma once

#include "GraphicsStructures/VertexElement.h"

namespace GraphicsStructures {
class Array { public: Array(unsigned int); ~Array(); int pad[3]; };
class SplatObjectVertexPool;
class SplatObject {
public:
    SplatObject(int,unsigned int,unsigned int,unsigned int,void*);
    void* materialInstance;
    void* unk4;
    SplatObjectVertexPool* vertexPool;
    Array arr;
    int colourMultiplier[4];
};
}
