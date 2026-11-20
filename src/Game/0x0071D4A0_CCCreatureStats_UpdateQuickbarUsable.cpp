#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)

namespace SmartData {
    class Attribute {
    public:
        int Get();
    };
}

class CCCreature {
public:
    char pad0[4];
    SmartData::Attribute id;
    int GetId() { return id.Get(); }
};

namespace std {
    template<class K, class V> struct map {
        int unk0;
        int unk4;
        unsigned count;
        int unkC;
        int unk10;
        unsigned size() const { return count; }
    };
}
struct QuickbarEntry {
    std::map<int, int> map;
    unsigned Size() { return map.size(); }
};

struct QuickbarSet {
    QuickbarEntry quickbars[5];
    int activeQuickbar;
    QuickbarEntry* GetActive() { return &quickbars[activeQuickbar]; }
};

class CreatureAbilities {
public:
    char pad0[0x14c];
    QuickbarEntry quickbars[5];
    int activeQuickbar;
    QuickbarEntry* GetActive() { QuickbarEntry* e = &quickbars[activeQuickbar]; _ReadWriteBarrier(); return e; }
};

class CCParty;
class IGUISystem {
public:
    char pad0[0x15c];
    SmartData::Attribute unk15C;
};

class CClientExoApp {
public:
    char pad0[0x158];
    IGUISystem* guiSystem;
    CCParty* GetParty();
    int GetControlledCreatureId();
};

extern CClientExoApp* g_clientExoApp;

class CCCreatureStats {
public:
    char pad0[0x5c];
    CCCreature* creature;
    char pad1[0x1b4 - 0x60];
    CreatureAbilities* creatureAbilities;
    char pad2[0x1bc - 0x1b8];
    unsigned quickbarCursor;
    void RefreshQuickslotUsable(unsigned char all);
    void PublishQuickslotReasons();
    void UpdateQuickbarUsable();
    void Advance(QuickbarEntry* e);
};

// FUNCTION: 0x0071D4A0
void CCCreatureStats::UpdateQuickbarUsable() {
    if (creature == 0) {
        return;
    }
    if (creatureAbilities == 0) {
        return;
    }
    IGUISystem* gui = g_clientExoApp->guiSystem;
    g_clientExoApp->GetParty();
    int controlled;
    if (g_clientExoApp == 0) {
        controlled = -1;
    } else {
        controlled = g_clientExoApp->GetControlledCreatureId();
    }
    CCCreature* c = creature;
    if (controlled != c->GetId()) {
        if (gui == 0) {
            return;
        }
        int guiId = gui->unk15C.Get();
        if (guiId != c->GetId()) {
            return;
        }
    }
    RefreshQuickslotUsable(0);
    Advance(creatureAbilities->GetActive());
}

__forceinline void CCCreatureStats::Advance(QuickbarEntry* e) {
    unsigned last = e->Size() - 1;
    _ReadWriteBarrier();
    if (quickbarCursor >= last) {
        PublishQuickslotReasons();
        quickbarCursor = 0;
    } else {
        quickbarCursor = quickbarCursor + 1;
    }
}
