#include "ECBase/ECDynArray.h"

namespace std { template<> void vector<unsigned int>::push_back(const unsigned int& value); }

class CCObject {
public:
    void UpdateRoom();
    char pad0[0x150];
    unsigned int roomId;
};

class CCCreature : public CCObject {
};

class CClientExoApp {
public:
    CCCreature* GetCreatureById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

class CCParty {
public:
    int pad0[0x234 / 4];
    ECBase::ECDynArray<unsigned int> activePartyIds;
    void GatherMemberRooms(ECBase::ECDynArray<unsigned int>* out, bool flag);
};

// FUNCTION: 0x00635FD0
void CCParty::GatherMemberRooms(ECBase::ECDynArray<unsigned int>* out, bool flag)
{
    unsigned int count = activePartyIds.size();
    for (unsigned int i = 0; i < count; ++i) {
        CCCreature* c = g_clientExoApp->GetCreatureById(activePartyIds[i]);
        if (c != 0) {
            if (flag) {
                c->UpdateRoom();
            }
            unsigned int room = c->roomId;
            if (room != 0xffffffff && out->IndexOf(room) == -1) {
                out->push_back(room);
            }
        }
    }
}
