#include "SmartData/Attribute.h"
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
    ECBase::ECDynArray<unsigned int> activePartyIds;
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
        ECBase::ECDynArray<unsigned int>& ids = self->activePartyIds;
        if (((Core*)&ids)->VectorContains((unsigned int*)&id)) {
            if (static_cast<const ECBase::ECDynArray<unsigned int>&>(ids)[0] != leaderId) {
                ((Core*)&ids)->VectorRemoveValue<void*>((void*)&id);
                ids.InsertAt(const_cast<unsigned int&>(id), 0);
                self->RebuildSelectedCreatures();
                self->RebuildBar();
            }
        }
    }
}
