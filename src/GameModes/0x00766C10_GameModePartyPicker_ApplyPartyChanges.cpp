#include <new>
#define wstring HeaderWideString
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#undef wstring

// Preserve the game's out-of-line string lifetime on the verified standard layout.
namespace std {
class wstring : public basic_string<wchar_t> {
public:
    wstring();
    ~wstring();
};
}

extern "C" void __cdecl _invalid_parameter_noinfo();

namespace SmartData {
template<class T> class Attribute {
public:
    char pad0[0xc];
    T value;
    T Get();
};
}

namespace ECBase {
template<class T> class ECDynArray {
public:
    virtual ~ECDynArray();
    T* begin;
    T* end;
    T* capacity;
    static T s_default;

    unsigned size() const {
        if (!begin)
            return 0;
        return end - begin;
    }

    __forceinline T& at(unsigned index) {
        if (index < size())
            return ElementAt(index);
        return s_default;
    }

    __forceinline T& ElementAt(unsigned index) {
        if (!(index < size()))
            _invalid_parameter_noinfo();
        return begin[index];
    }

    T& operator[](unsigned index);
};
}

class CCCreature {
public:
    char pad0[4];
    SmartData::Attribute<unsigned> id;
    char pad14[0xb8 - 0x14];
    std::wstring name;
    bool ReleasePortrait();
};

class CCParty {
public:
    bool IsInCamp();
    unsigned GetHero();
    int IsInPartyPool(unsigned id);
    int ForScript_GetFollowerApproval(unsigned id);
    void SetFollowerState(unsigned id, int state);
};

class CCModule {
public:
    char pad0[4];
    SmartData::Attribute<unsigned> id;
};

class CDataArrays {
public:
    virtual ~CDataArrays();
    int unk4[7];
    void SetObject(unsigned index, unsigned value);
};

class CScriptEvent : public CDataArrays {
public:
    CScriptEvent();
    int type;
    unsigned creator;
    unsigned target;
    std::wstring ownScript;
    void* resourceNames;
    void* attachedPointers;
};

class AIMaster {
public:
    int AddEventDeltaTime(int days, int ms, unsigned source, unsigned target,
                          int eventType, CScriptEvent* event);
};

class CClientExoApp {
public:
    char pad0[0x1ac];
    AIMaster* aiMaster;
    __forceinline AIMaster* GetAIMaster() { return aiMaster; }
    CCModule* GetModule();
    CCParty* GetParty();
    CCCreature* GetCreatureById(unsigned id);
};
extern CClientExoApp* g_clientExoApp;

class OnlineFeatures {
public:
    void SendOnlineTelemetry(unsigned category, unsigned tag, std::wstring* text, int flags);
};

class EclipseGame {
public:
    static EclipseGame* Get();
    OnlineFeatures* GetOnlineFeatures();
};

class GameModePartyPicker {
public:
    struct StageEntry {
        unsigned creature;
        CCCreature* clone;
        int state;
        char padC[0x18];
        int slot;
        char pad28[0xc];
    };
    char pad0[0x88];
    ECBase::ECDynArray<StageEntry> entries;
    void ApplyPartyChanges();
};

#pragma strict_gs_check(on)
// FUNCTION: 0x00766C10
void GameModePartyPicker::ApplyPartyChanges()
{
    CCModule* module = g_clientExoApp->GetModule();
    unsigned moduleId = module->id.Get();
    CScriptEvent* events[4] = {};
    unsigned count = entries.size();
    unsigned i = 0;
    if (count > 0) {
        do {
            StageEntry* entry = &entries.at(i);
            CCParty* party = g_clientExoApp->GetParty();
            if (EclipseGame::Get()) {
                unsigned id = entries.at(i).creature;
                CCCreature* creature = g_clientExoApp->GetCreatureById(id);
                if (creature && creature->name.length() && party->IsInPartyPool(creature->id.Get())
                    && creature->id.Get() != party->GetHero()) {
                    std::wstring text;
                    int approval = party->ForScript_GetFollowerApproval(creature->id.Get());
                    const wchar_t* name = creature->name._Myres >= 8
                        ? *reinterpret_cast<wchar_t**>(creature->name.buffer) : creature->name.buffer;
                    ECBase::ECString::Format(&text, (unsigned short*)L"%s/%d", name, approval);
                    EclipseGame::Get()->GetOnlineFeatures()->SendOnlineTelemetry('GAME', 'FRAT', &text, 0);
                }
            }

            switch (entry->state) {
            case 1: {
                if (entry->slot >= 0 && entry->slot < 4) {
                    CScriptEvent* event = new CScriptEvent;
                    event->creator = moduleId;
                    unsigned id = entry->creature;
                    event->SetObject(0, id);
                    event->type = 0x42;
                    int slot = entry->slot;
                    events[slot] = event;

                    if (EclipseGame::Get()) {
                        unsigned selectedId = entries[i].creature;
                        CCCreature* creature = g_clientExoApp->GetCreatureById(selectedId);
                        if (creature && creature->id.Get() != party->GetHero()) {
                            EclipseGame::Get()->GetOnlineFeatures()->SendOnlineTelemetry(
                                'GAME', 'GFLW', &creature->name, 0);
                        }
                    }
                }
                break;
            }
            case 2: {
                unsigned id = entry->creature;
                CCCreature* creature = g_clientExoApp->GetCreatureById(id);
                CCParty* current = g_clientExoApp->GetParty();
                if (current && !current->IsInCamp() && creature)
                    creature->ReleasePortrait();
                id = entry->creature;
                current->SetFollowerState(id, 2);

                CScriptEvent* event = new CScriptEvent;
                event->creator = moduleId;
                id = entry->creature;
                event->SetObject(0, id);
                event->type = 0x43;
                g_clientExoApp->GetAIMaster()->AddEventDeltaTime(0, 0, moduleId, moduleId, 10, event);
                break;
            }
            }
        } while (++i < count);
    }

    for (unsigned slot = 0; slot < 4; ++slot) {
        if (events[slot])
            g_clientExoApp->GetAIMaster()->AddEventDeltaTime(0, 0, moduleId, moduleId, 10, events[slot]);
    }

    CScriptEvent* event = new CScriptEvent;
    event->creator = moduleId;
    event->type = 0x47;
    g_clientExoApp->GetAIMaster()->AddEventDeltaTime(0, 0, moduleId, moduleId, 10, event);
}

