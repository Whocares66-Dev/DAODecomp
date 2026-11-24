// Candidate for 0x005DE180 CClientOptions::HandleMessage_SetClientOptionMessage.

// Supply the string operations used here while retaining the verified header's
// storage declaration and the ECBase::ECString member-function identities.
#define unk find(wchar_t c, unsigned int pos) const; \
    wstring substr(unsigned int pos, unsigned int count) const; int unk
#include "SetClientOptionMessage.h"
#undef unk

class IAttribute {
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual unsigned int GetMemberId(ECBase::ECString* name);
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void SetValue(void* value);
};

class Stub {
public:
    IAttribute* CallVirtualSlot0(unsigned int id);
};

class CClientOptions {
public:
    void ApplyAudioOptions();
    bool HandleMessage_SetClientOptionMessage(SetClientOptionMessage* msg);
};

#pragma strict_gs_check(on)

// FUNCTION: 0x005DE180
bool CClientOptions::HandleMessage_SetClientOptionMessage(SetClientOptionMessage* msg)
{
    ECBase::ECString* name = &msg->name;
    int dot = name->find(L'.', 0);
    if (dot >= 0) {
        ECBase::ECString prefix = name->CheckedSubstring(0, dot);
        ECBase::ECString rest = name->CheckedSubstring(dot + 1, 0xffffffff);
        unsigned int id = ((IAttribute*)((char*)this + 0x1c))->GetMemberId(&prefix);
        IAttribute* sub = ((Stub*)((char*)this + 0x1c))->CallVirtualSlot0(id);
        unsigned int id2 = sub->GetMemberId(&rest);
        IAttribute* sub2 = ((Stub*)sub)->CallVirtualSlot0(id2);
        sub2->SetValue((char*)msg + 0x20);
    } else {
        unsigned int id = ((IAttribute*)((char*)this + 0x1c))->GetMemberId(name);
        IAttribute* sub = ((Stub*)((char*)this + 0x1c))->CallVirtualSlot0(id);
        sub->SetValue((char*)msg + 0x20);
    }
    ApplyAudioOptions();
    return true;
}
