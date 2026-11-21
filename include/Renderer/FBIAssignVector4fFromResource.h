#pragma once

namespace Math {
class VectorUA4f {
public:
    VectorUA4f(const void* src);

};
}

namespace Renderer {
class FrameBufferInstruction {
public:
    FrameBufferInstruction() {
        enabled = 0;
        unk8 = 4;
    }
    virtual ~FrameBufferInstruction() {}
    virtual void Execute() = 0;
    virtual void Refresh();
    unsigned char enabled;
    unsigned char pad5;
    unsigned short pad6;
    int unk8;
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

