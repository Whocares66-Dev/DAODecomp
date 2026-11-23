#pragma once

// Callers may rename their former stand-ins before including this header.
// Use the canonical declarations even when those headers were included first.
#ifdef FrameBufferInstruction
#define FB_ASSIGN_FLOAT_EXECUTE _purecall
#else
#define FB_ASSIGN_FLOAT_EXECUTE Execute
#endif
#pragma push_macro("FBFloat32Resource")
#pragma push_macro("FrameBufferInstruction")
#undef FBFloat32Resource
#undef FrameBufferInstruction
#include "Renderer/FBFloat32Resource.h"
#define _purecall Execute
// Preserve the base initialization used by the assignment instruction.
#define unk8 unk8; FrameBufferInstruction() : enabled(0), unk8(1) {}
#include "Renderer/FrameBufferInstruction.h"
#undef unk8
#undef _purecall

namespace Renderer {
float FBFloat32Resource::GetValue() {
    if (ramp.active) return ramp.current;
    return value;
}

class FBIAssignFloat32FromResource : public FrameBufferInstruction {
public:
    unsigned char EnabledFlag() const { return enabled; }
    void SetEnabledFlag(unsigned char value) { enabled = value; }
    __declspec(property(get=EnabledFlag, put=SetEnabledFlag)) unsigned char field4;
    float* field0C;
    FBFloat32Resource* field10;
    FBIAssignFloat32FromResource(void* resource, void* filter, const wchar_t* param);
    virtual void FB_ASSIGN_FLOAT_EXECUTE();
};
}

#pragma pop_macro("FrameBufferInstruction")
#pragma pop_macro("FBFloat32Resource")
#undef FB_ASSIGN_FLOAT_EXECUTE
