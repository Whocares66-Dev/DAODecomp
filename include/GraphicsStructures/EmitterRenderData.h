#pragma once
#include "ECBase/ECDynArray.h"

class RenderObj {
public:
    virtual ~RenderObj();
};

template<> ECBase::ECDynArray<int>::~ECDynArray();  // out of line in the exe

namespace GraphicsStructures {
class EmitterRenderData {
public:
    ~EmitterRenderData();
    RenderObj* first;  // +0x0
    int unk4;  // +0x4 own, 1 files
    RenderObj* second;  // +0x8 own, 1 files
    ECBase::ECDynArray<int> list;  // +0xC own, 1 files
};
}
