// Candidate for 0x00636180 CCParty::SetLeader.

#include "CTlkTable.h"  // verified class header (tools/adopt.py)
class Core {
public:
    int pad0[1];
    void* first;
    void* last;
    template<class T> bool VectorContains(T* value);
    template<class T> void VectorRemoveValue(T value);
};

namespace ECBase {
template<> struct ECDynArray<void*> {
    std::vector<void*> storage;
    void InsertAt(void* value, unsigned int index);
};
template<> struct ECDynArray<unsigned int> {
    std::vector<unsigned int> storage;
    static unsigned int s_default;
};
}

namespace SmartData {
template<class T> class Attribute {
public:
    int data[3];
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void Set(unsigned int value);
};

}

struct CAppearance {
    char pad0[0x50];
    unsigned char gender;
};

struct CCCreature {
    char pad0[0x7b0];
    CAppearance* appearance;
};

class CClientExoApp {
public:
    CCCreature* GetCreatureById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;
extern CTlkTable* g_tlkTable;
extern bool DAT_00AF1110;
extern bool DAT_00AF1111;

class CCParty {
public:
    int pad0[0x1E8 / 4];
    SmartData::Attribute<unsigned int> leader;
    int pad1[(0x234 - 0x1F8) / 4];
    ECBase::ECDynArray<void*> activePartyIds;
    void RebuildSelectedCreatures();
    void RebuildBar();
    void SetLeader(volatile unsigned int id);
};

// FUNCTION: 0x00636180
void CCParty::SetLeader(volatile unsigned int id)
{
    register unsigned int leaderId = id;
    CCParty* self = this;
    CCCreature* creature = g_clientExoApp->GetCreatureById(leaderId);
    if (creature != 0) {
        self->leader.Set(leaderId);
        if (creature->appearance->gender == 2)
            g_tlkTable->SetGender(DAT_00AF1111);
        else
            g_tlkTable->SetGender(DAT_00AF1110);
        ECBase::ECDynArray<void*>& ids = self->activePartyIds;
        if (((Core*)&ids.storage)->VectorContains((unsigned int*)&id)) {
            unsigned int* p = (unsigned int*)ids.storage.first;
            unsigned int n;
            if (p == 0 || (n = ((int)ids.storage.last - (int)p) >> 2) == 0) {
                p = &ECBase::ECDynArray<unsigned int>::s_default;
            } else {
                if (!(n > 0)) _invalid_parameter_noinfo();
                p = (unsigned int*)ids.storage.first;
            }
            if (*p != leaderId) {
                ((Core*)&ids.storage)->VectorRemoveValue<void*>((void*)&id);
                ids.InsertAt((void*)&id, 0);
                self->RebuildSelectedCreatures();
                self->RebuildBar();
            }
        }
    }
}
