#include <windows.h>

namespace std {
struct wstring {
    int pad[7];
    wstring();
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace Multithreading {
template <class T>
struct SynchSafePointer {
    int unk0[2];
    void Release();
    ~SynchSafePointer() { Release(); }
};
}

namespace Renderer {
class FrameBufferResource {
public:
    virtual void SetAttribute() = 0;
    virtual bool Create() = 0;
    virtual void OnEvent();
    virtual ~FrameBufferResource() {}
    virtual void BlendFrom();
    int kind;
    int exposeMode;
    std::wstring name;
    unsigned char dirty;
    unsigned char exposed;
    unsigned char animatable;
    unsigned char unk2B;
};

class FBTextureResource : public FrameBufferResource {
public:
    virtual void SetAttribute();
    virtual bool Create();
    virtual ~FBTextureResource();
    Multithreading::SynchSafePointer<int> sp;
    std::wstring text;
};

// FUNCTION: 0x004618F0
FBTextureResource::~FBTextureResource() {
}
}

