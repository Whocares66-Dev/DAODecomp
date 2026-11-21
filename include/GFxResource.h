#pragma once
#include <windows.h>

class GNewOverrideBase {};
class GFxResource : public GNewOverrideBase {
public:
    GFxResource() : unk4(1), unk8(0) {}
    virtual ~GFxResource();
    virtual void vfunction2(void* out);
    virtual int vf08();
    LONG unk4;
    void* unk8;
    void Release();
};

