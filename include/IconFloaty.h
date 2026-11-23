#pragma once
#include "Floaty.h"

__declspec(noinline) void Floaty::Init(bool announce, void* obj, unsigned int id)
{
    unk1C = -1.0f;
    unk10 = obj;
    unk14 = id;
    unk18 = false;
    unk20 = false;
    unk21 = false;
    unk22 = false;
    unk24 = 0;
    unk40 = 0;
    unk44 = 0;
    unk48 = 0;
}

class IconFloaty : public Floaty {
public:
    IconFloaty();
    virtual void Init(bool announce, void* obj, unsigned int id);
    virtual bool IsKind(int kind);
    virtual void SetIcon(const std::wstring* name);
    int unk4C;
};
