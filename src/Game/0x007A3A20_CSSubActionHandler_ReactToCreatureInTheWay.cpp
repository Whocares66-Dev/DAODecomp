// Candidate for 0x007A3A20 CSSubActionHandler::ReactToCreatureInTheWay.

namespace SmartData {
class Attribute {
public:
    int pad[1];
    unsigned int Get();
};
}

class MovementPath {
public:
    int inTheWayState;
    int inTheWayTimerMs;
    static int __cdecl RandomWaitMs();
};

class CCParty {
public:
    int GetFollowerSlot(unsigned int a, unsigned int b);
};

class CCCreature {
public:
    char pad0[4];
    SmartData::Attribute attr;
    char pad1[0xc90 - 8];
    int ghost;
    MovementPath* Movement();
    bool IsActivePartyMember();
};

namespace ECBase {
template<class T> class ECDynArray {
public:
    int pad;
    T* first;
    T* last;
    T& operator[](unsigned int index);
};
}

class CClientExoApp {
public:
    CCParty* GetParty();
};

extern CClientExoApp* g_clientExoApp;
unsigned int __cdecl RandomBelow(unsigned int param_1);
int __fastcall ControlledCreatureId(CCParty* party);

class CSSubActionHandler {
public:
    virtual ~CSSubActionHandler();
    virtual void Initialize();
    virtual void Execute();
    virtual void vf0C();
    virtual void* vf10();
    static void __cdecl ReactToCreatureInTheWay(CCCreature* creature, ECBase::ECDynArray<CCCreature*>* list);
};

// FUNCTION: 0x007A3A20
void __cdecl CSSubActionHandler::ReactToCreatureInTheWay(CCCreature* creature, ECBase::ECDynArray<CCCreature*>* list)
{
    static int s_reactBaseChance = 50;
    static int s_reactChancePerCreature = 20;
    MovementPath* mp = creature->Movement();
    if (creature->ghost == 0 && mp != 0 && mp->inTheWayState != 3) {
        if (list->first != 0) {
          int count = ((int)list->last - (int)list->first) >> 2;
          if (count >= 1) {
            CCCreature* other = list->operator[](0);
            if (other != 0 && other->ghost == 0) {
                CCParty* party = g_clientExoApp->GetParty();
                if (mp->inTheWayState == 0) {
                    if (creature->IsActivePartyMember() && other->IsActivePartyMember()) {
                        if (party != 0) {
                            unsigned int a = creature->attr.Get();
                            unsigned int ctrl = ControlledCreatureId(party);
                            if (a == ctrl) {
                                mp->inTheWayState = 2;
                                return;
                            }
                            unsigned int b = other->attr.Get();
                            if (b != ctrl) {
                                int sb = party->GetFollowerSlot(b, ctrl);
                                int sa = party->GetFollowerSlot(a, ctrl);
                                if (sa < sb) {
                                    mp->inTheWayState = 2;
                                    return;
                                }
                            }
                            mp->inTheWayState = 4;
                            mp->inTheWayTimerMs = MovementPath::RandomWaitMs();
                            return;
                        }
                    } else {
                        unsigned int r = RandomBelow(100);
                        if ((int)r <= s_reactBaseChance - (count - 1) * s_reactChancePerCreature) {
                            mp->inTheWayState = 2;
                            return;
                        }
                        mp->inTheWayState = 4;
                        mp->inTheWayTimerMs = MovementPath::RandomWaitMs();
                    }
                }
            }
        }
    }
    }
}

