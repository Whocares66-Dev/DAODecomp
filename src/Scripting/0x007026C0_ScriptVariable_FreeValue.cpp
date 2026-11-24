// Candidate for 0x007026C0 ScriptVariable::FreeValue.

#include "Command.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECString.h"
namespace std {

}

namespace ECMemory {
    void __cdecl Free(void* p);
}

struct Stub {
    void NoOp();
};



struct VObj {
    virtual void vf0(int);
};

struct ScriptRecord {
    int pad0[2];
    unsigned char type;
    char pad1[3];
    void* value;
};

// FUNCTION: 0x007026C0
void __cdecl ScriptVariable_FreeValue(void* record)
{
    ScriptRecord* r = (ScriptRecord*)record;
    switch (r->type) {
    case 5: {
        void* p = r->value;
        if (p != 0) {
            ((Stub*)p)->NoOp();
            ECMemory::Free(p);
            return;
        }
        break;
    }
    case 9: {
        Command* c = (Command*)r->value;
        if (c != 0) {
            c->FreeData();
            ECMemory::Free(c);
            return;
        }
        break;
    }
    case 8:
    case 10:
    case 11:
        {
            VObj* v = (VObj*)r->value;
            if (v != 0) {
                v->vf0(1);
                return;
            }
        }
        break;
    case 3:
    case 12: {
        void* p = r->value;
        if (p != 0) {
            ((ECBase::ECString*)p)->~ECString();
            ECMemory::Free(p);
        }
        break;
    }
    case 4:
    case 6:
    case 7:
        break;
    default:
        return;
    }
}
