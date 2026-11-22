#include <windows.h>
#include "ResourceHandle.h"  // verified class header (tools/adopt.py)

class CCObject {
public:
    void* GetModelObject();
};

class CCCreature : public CCObject {
public:
    bool UpdatePortrait();
    char pad0[0x7b0];
    void* unk7b0;
};

namespace SmartData {
class Attribute {
public:
    char pad[0x7d];
    CCCreature* Get();
};
}

namespace Multithreading {
class SynchSafePointer {
public:
    int pad[2];
    SynchSafePointer(void* object);
    void Release();
    ~SynchSafePointer() { Release(); }
};
}

namespace GUI {
namespace GUIPaperdoll {
class GUIPaperdoll {
public:
    bool HandleMessage_UpdatePortraitMessage(void* msg);
    char pad0[0x5c];
    SmartData::Attribute attr;
    bool flagD9;
};
}
}

// FUNCTION: 0x007BC6C0
bool GUI::GUIPaperdoll::GUIPaperdoll::HandleMessage_UpdatePortraitMessage(void* msg)
{
    if (flagD9) {
        if (attr.Get() != 0) {
            CCObject* obj = attr.Get();
            void* m = obj->GetModelObject();
            char* edi = m ? (char*)m - 8 : 0;
            CCCreature* c = attr.Get();
            char* ebx = (char*)c->unk7b0;
            typedef const ResourceHandle* (__thiscall *Fn)(void*);
            const ResourceHandle* r = ((Fn)((*(void***)edi)[57]))(edi);
            ((ResourceHandle*)(ebx + 0x1e4))->operator=(*r);
            CCCreature* u = attr.Get();
            u->UpdatePortrait();
            Multithreading::SynchSafePointer tmp(0);
            CCCreature* c2 = attr.Get();
            char* ebx2 = (char*)c2->unk7b0;
            ((ResourceHandle*)(ebx2 + 0x1e4))->operator=(*(const ResourceHandle*)&tmp);
        }
    }
    return true;
}
