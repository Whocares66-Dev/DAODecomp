#include "SmartData/Attribute.h"
// Candidate for 0x0063E530 GUI::GUIFloatyLayer::AddFloaty

#include "Floaty.h"  // verified class header (tools/adopt.py)
class CCObject {
public:
    char pad0[4];
};



struct FloatyPairRef {
    unsigned int id;
    void* ref;
    void* out;
    int pad[2];
};

namespace GUI {
class GUIFloatyLayer {
public:
    void* CreateFloaty(int kind);
    void FUN_004DB640(void** a, FloatyPairRef* b);
    unsigned int AddFloaty(CCObject* owner, int kind);
};
}

// FUNCTION: 0x0063E530
unsigned int GUI::GUIFloatyLayer::AddFloaty(CCObject* owner, int kind)
{
    static unsigned int s_lastFloatyId;
    if (owner != 0) {
        if (((SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*)((char*)owner + 4))->Get() != -1) {
            s_lastFloatyId = s_lastFloatyId + 1;
            Floaty* f = (Floaty*)CreateFloaty(kind);
            if (f != 0) {
                f->Init(true, owner, s_lastFloatyId);
                FloatyPairRef p;
                p.id = s_lastFloatyId;
                p.ref = f;
                FUN_004DB640(&p.out, &p);
            }
            return s_lastFloatyId;
        }
    }
    return 0;
}
