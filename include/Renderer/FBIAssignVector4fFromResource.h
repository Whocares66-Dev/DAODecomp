#pragma once
#include "Renderer/FrameBufferInstruction.h"

namespace Math {
class VectorUA4f {
public:
    VectorUA4f(const void* src);

};
}

namespace Renderer {
class FBIAssignVector4fFromResource : public Renderer::FrameBufferInstruction {
public:
    virtual void Execute();  // override slot 1, matched, 0x0045D6D0
    FBIAssignVector4fFromResource(void* resource, void* filter, wchar_t* param);
    Math::VectorUA4f* dest;  // +0xC own, 2 files
    char* srcBase;  // +0x10 own, 2 files
};
}

