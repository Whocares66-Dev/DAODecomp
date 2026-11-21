#pragma once

class RenderObj {
public:
    virtual ~RenderObj();
};

namespace ECBase {
template <class T>
class ECDynArray {
public:
    ~ECDynArray();
};
}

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
