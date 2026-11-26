#include "CCParty.h"
#include "SmartData/Attribute.h"
#include <vector>
#include "ECBase/ECDynArray.h"
#include "CCCreature.h"
#include "CClientExoApp.h"
#include "LodManager.h"
#include "MessageRegistry.h" // verified class header (tools/adopt.py)
#include "CGameObject.h" // verified class header (tools/adopt.py)
#include "FocusCameraOnObject.h" // verified class header (tools/adopt.py)
#include "Inventory.h"
#include "Stub.h"
#include <windows.h>
#include <xmmintrin.h>
#include "HideUberAlertMessage.h"
#include "MessageRegistry.h"
#include "Messages/Private/MessageHandler.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "PartyMemberApproval.h"

template<> inline __declspec(noinline) void std::vector<PartyMemberApproval*>::_Tidy()
{
    if (_Myfirst != 0) {
        _Destroy(_Myfirst, _Mylast);
        this->_Alval.deallocate(_Myfirst, _Myend - _Myfirst);
    }
    _Myfirst = 0;
    _Mylast = 0;
    _Myend = 0;
}

template<> inline ECBase::ECDynArray<PartyMemberApproval*>::~ECDynArray() {}

struct AlertMessage {
    int pad0;
    int unk4;
};

inline Messages::Private::MessageHandler::MessageHandler() { }

extern "C" void __cdecl _invalid_parameter_noinfo();
extern CClientExoApp* g_clientExoApp;
extern LodManager g_lodManager;

class PlotManager
{
public:
    char pad0[0x6c];
    PlotManager();
    bool LoadPlotResources();
};

class CCPlayer
{
public:
    void SetControlled(void* creature);
};

namespace Messages
{
void Send(void* msg, void* controller);
}

struct FocusMessageScope {
    FocusCameraOnObject msg;
    __forceinline FocusMessageScope(unsigned int id) { msg.unk4 = id; }
};

class BackpackSortTarget
{
public:
    virtual void vslot0();
    virtual void vslot1();
    virtual void vslot2();
    virtual void vslot3();
    virtual void vslot4();
    virtual void vslot5();
    virtual void vslot6();
    virtual void vslot7();
    virtual void vslot8();
    virtual void vslot9();
    virtual void vslot10();
    virtual void vslot11();
    virtual void vslot12();
    virtual void vslot13();
    virtual void vslot14();
    virtual void vslot15();
    virtual void vslot16();
    virtual void vslot17();
    virtual void vslot18();
    virtual void vslot19();
    virtual void vslot20();
    virtual void SetSort(int sort);
};

class BackpackOwner
{
public:
    char pad0[0x38];
    BackpackSortTarget sub;
};

class PartyFollow
{
public:
    float* WouldBeLocation(float* out, void* follower, void* leader, unsigned int slot, int arrival);
};

struct __declspec(align(16)) WouldBeVec4 {
    float f[4];
};

struct CharacterSelectMessage {
    int unk0;
    unsigned int characterId;
};

// From src/Game/0x0062EB50_CCParty_FlipFormationSide.cpp

// FUNCTION: 0x0062EB50
void CCParty::FlipFormationSide()
{
    static float s_formationFlipMinSeconds = 0.26f;
    if (this->sideFlipTimer > s_formationFlipMinSeconds) {
        this->followAccumulator = -0.5f;
        this->sideFlipTimer = 0.0f;
        this->formationSide = (this->formationSide == 0);
    }
}

// From src/Game/0x0062EC60_CCParty_HandleMessage_ToggleRunWalkMessage.cpp
// FUNCTION: 0x0062EC60
bool CCParty::HandleMessage_ToggleRunWalkMessage(void* message)
{
    this->runWalk = (this->runWalk == false);
    return true;
}

// From src/Game/0x0062F390_CCParty_GetHero.cpp
// FUNCTION: 0x0062F390
unsigned int CCParty::GetHero()
{
    return ((SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                SmartData::ObserverNotification>*)((char*)this + 0x1F8))
        ->Get();
}

// From src/Game/0x0062F9F0_CCParty_IsPerceivingHostiles.cpp
// FUNCTION: 0x0062F9F0
bool CCParty::IsPerceivingHostiles()
{
    bool found = false;
    for (unsigned i = 0; i < activePartyIds.size(); ++i) {
        CCCreature* creature = g_clientExoApp->GetCreatureById(activePartyIds[i]);
        if (creature && creature->IsPerceivingHostiles()) {
            found = true;
            break;
        }
    }
    return found;
}

// From src/Game/0x00630040_CCParty_RefreshMembers.cpp
// FUNCTION: 0x00630040
void CCParty::RefreshMembers()
{
    unsigned int count = activePartyIds.size();
    for (unsigned int i = 0; i < count; ++i) {
        CCCreature* c = g_clientExoApp->GetCreatureById(activePartyIds[i]);
        if (c != 0) {
            c->UpdatePartyAreaSlot();
        }
    }
}

// From src/Game/0x006300B0_CCParty_RemoveMembersAreaEntries.cpp
// FUNCTION: 0x006300B0
void CCParty::RemoveMembersAreaEntries()
{
    unsigned int count = activePartyIds.size();
    for (unsigned int i = 0; i < count; ++i) {
        CCCreature* c = g_clientExoApp->GetCreatureById(activePartyIds[i]);
        if (c != 0) {
            c->ReleaseAreaSlot();
        }
    }
}

// From src/Game/0x00631850_CCParty_IndexOfActiveMember.cpp
// FUNCTION: 0x00631850
int CCParty::IndexOfActiveMember(unsigned int value)
{
    return activePartyIds.IndexOf(value);
}

// From src/Game/0x00631D90_CCParty_GetFollowerSlot.cpp
// FUNCTION: 0x00631D90
int CCParty::GetFollowerSlot(unsigned int a, unsigned int b)
{
    int iVar1 = IndexOfActiveMember(b);
    int iVar2 = IndexOfActiveMember(a);
    if (iVar2 == 0) {
        return iVar1 - 1;
    }
    if (iVar2 > 0) {
        return iVar2 - 1;
    }
    unsigned int n = GetActiveCount();
    unsigned int v = a;
    iVar2 = nonPartyFollowerIds.IndexOf(v);
    if (iVar2 >= 0) {
        return (int)(n + (unsigned int)iVar2) - 1;
    }
    return -1;
}

// From src/Game/0x006342E0_CCParty_ForScript_AddNonPartyFollower.cpp
// FUNCTION: 0x006342E0
int CCParty::ForScript_AddNonPartyFollower(unsigned int id)
{
    CCCreature* creature = g_clientExoApp->GetCreatureById(id);
    if (creature == 0) {
        return 0;
    }
    if (!nonPartyFollowerIds.VectorContains(id)) {
        if (!poolMembers.GetValueAddress()->VectorContains(id)) {
            nonPartyFollowerIds.push_back(id);
            creature->UpdateAILevel();
            creature->lodClass = 0;
            if (!static_cast<unsigned char>(creature->IsActive())) {
                creature->SetActive(1);
            }
            g_lodManager.bandPassTimer = -1.0f;
            vf64();
            return 1;
        }
    }
    return 0;
}

// From src/Game/0x00636E20_CCParty_HandleMessage_SelectNextCharacterMessage.cpp
// FUNCTION: 0x00636E20
bool CCParty::HandleMessage_SelectNextCharacterMessage(int message)
{
    return CycleSelection(1);
}

// From src/Game/0x00636E30_CCParty_HandleMessage_SelectPreviousCharacterMessage.cpp
// FUNCTION: 0x00636E30
bool CCParty::HandleMessage_SelectPreviousCharacterMessage(void* message)
{
    return CycleSelection(-1);
}

// From src/Game/0x00638560_CCParty_RestoreSelection.cpp
// FUNCTION: 0x00638560
void CCParty::RestoreSelection()
{
    if (this->controlledIdAcrossLoad != 0xffffffff) {
        this->SetSelection(this->controlledIdAcrossLoad, 0, 1);
    }
}

// From src/Game/0x00639D30_CCParty_GetClassInfo.cpp
// FUNCTION: 0x00639D30
Messages::ClassInfo* CCParty::GetClassInfo()
{
    return (Messages::ClassInfo*)(StaticClassInfo());
}

// From src/Game/0x00639DA0_CCParty_GetOwnerId.cpp
// FUNCTION: 0x00639DA0
unsigned int CCParty::GetOwnerId()
{
    return ((SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                SmartData::ObserverNotification>*)((char*)this - 0x6C))
        ->Get();
}

// From src/Game/0x0063B830_CCParty_RegisterMessageHandlers.cpp
// FUNCTION: 0x0063B830
void CCParty::RegisterMessageHandlers()
{
    CCParty* self = (CCParty*)MessageRegistry::Get();
    self->RegisterHandler_SelectCharacterMessage();
    self = (CCParty*)MessageRegistry::Get();
    self->RegisterHandler_SelectNextCharacterMessage();
    self = (CCParty*)MessageRegistry::Get();
    self->RegisterHandler_SelectPreviousCharacterMessage();
    self = (CCParty*)MessageRegistry::Get();
    self->RegisterHandler_SelectPartyMemberIndexMessage();
    self = (CCParty*)MessageRegistry::Get();
    self->RegisterHandler_ToggleFullPartySelectMessage();
    self = (CCParty*)MessageRegistry::Get();
    self->RegisterHandler_ToggleHoldPartyMessage();
    self = (CCParty*)MessageRegistry::Get();
    self->RegisterHandler_HideAlertMessage();
    self = (CCParty*)MessageRegistry::Get();
    self->RegisterHandler_HideUberAlertMessage();
    self = (CCParty*)MessageRegistry::Get();
    self->RegisterHandler_ApplyPartyPickerChangesMessage();
    self = (CCParty*)MessageRegistry::Get();
    self->RegisterHandler_ToggleRunWalkMessage();
}

// From src/Game/0x0062EBC0_CCParty_EnsurePlotManager.cpp
// FUNCTION: 0x0062EBC0
int CCParty::EnsurePlotManager()
{
    if (plotManager == 0) {
        plotManager = new PlotManager();
        if (plotManager != 0) {
            if (plotManager->LoadPlotResources()) {
                return 1;
            }
        }
        return 0;
    }
    return 1;
}

// From src/Game/0x0062F260_CCParty_SetControlled.cpp
// FUNCTION: 0x0062F260
void CCParty::SetControlled(unsigned int id)
{
    CCPlayer* player = g_clientExoApp->player;
    if (player != 0) {
        void* creature = (void*)g_clientExoApp->GetObjectById(id);
        player->SetControlled(creature);
        if (g_clientExoApp != 0) {
            FocusMessageScope scope(id);
            FocusCameraOnObject& msg = scope.msg;
            void* controller = g_clientExoApp->gameModeController;
            Messages::Send(&msg, controller);
        }
    }
    this->vf64();
}

// From src/Game/0x00630380_CCParty_SetBackpackSort.cpp
// FUNCTION: 0x00630380
void CCParty::SetBackpackSort(int sort)
{
    if (this->inventory != 0) {
        SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage,
            SmartData::ObserverNotification>* attr = (SmartData::Attribute<int, SmartData::NoMemberLookup,
            SmartData::InternalStorage, SmartData::ObserverNotification>*)((char*)this->inventory + 8);
        if (attr->Get()) {
            Stub* stub = (Stub*)attr;
            BackpackOwner* owner = *(BackpackOwner**)stub->GetAddress_0xC();
            owner->sub.SetSort(sort);
        }
    }
}

// From src/Game/0x00632640_CCParty_GetFollowerWouldBeLocation.cpp
// FUNCTION: 0x00632640
bool CCParty::GetFollowerWouldBeLocation(unsigned int a, unsigned int b, float* out)
{
    if (a != b) {
        unsigned int slot = GetFollowerSlot(a, b);
        void* follower = g_clientExoApp->GetCreatureById(a);
        void* leader = g_clientExoApp->GetCreatureById(b);
        WouldBeVec4 local;
        float* r = this->partyFollow->WouldBeLocation((float*)&local, follower, leader, slot, 0);
        *(__m128*)out = *(__m128*)r;
        return true;
    }
    return false;
}

// From src/Game/0x00639F90_CCParty_HandleMessage_SelectCharacterMessage.cpp
// FUNCTION: 0x00639F90
bool CCParty::HandleMessage_SelectCharacterMessage(CharacterSelectMessage* message)
{
    this->Select(message->characterId, false);
    return true;
}

// From src/Game/0x00630A00_CCParty_RegisterHandler_HideUberAlertMessage.cpp
namespace Registration
{
class CCParty : public ::CCParty
{
public:
    static int* StaticClassInfo();
    void RegisterHandler_HideUberAlertMessage();
};
}

typedef Messages::Private::MemberFunctionMessageHandler<CCParty, HideUberAlertMessage, &CCParty::HandleMessage>
    HideUberAlertHandler;

template <> inline HideUberAlertHandler::MemberFunctionMessageHandler()
{
    typedef bool (CCParty::*Callback)(const HideUberAlertMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = &CCParty::HandleMessage;
}

// FUNCTION: 0x00630A00
void Registration::CCParty::RegisterHandler_HideUberAlertMessage()
{
    HideUberAlertHandler* h;
    void* mem = ::operator new(sizeof(HideUberAlertHandler));
    if (mem != 0) {
        h = new (mem) HideUberAlertHandler();
    } else {
        h = 0;
    }
    if (!(HideUberAlertMessage::GetType::s_guard & 1)) {
        HideUberAlertMessage::GetType::s_guard |= 1;
        HideUberAlertMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    ((MessageRegistry*)this)
        ->Register(
            (unsigned int*)StaticClassInfo(), (unsigned int*)&HideUberAlertMessage::s_classInfo, (unsigned int)h);
}

// From src/Game/0x0062F240_CCParty_HandleMessage_HideUberAlertMessage.cpp
// FUNCTION: 0x0062F240
bool CCParty::HandleMessage_HideUberAlertMessage(void* msg)
{
    notifications.HideUberAlert();
    return true;
}

// From src/Game/0x0062F220_CCParty_HandleMessage_HideAlertMessage.cpp
// FUNCTION: 0x0062F220
bool CCParty::HandleMessage_HideAlertMessage(AlertMessage* message)
{
    this->notifications.RemoveByType(message->unk4);
    return true;
}

// From src/Game/0x006341C0_CCParty_ForScript_GetFollowerApproval.cpp
// FUNCTION: 0x006341C0
int CCParty::ForScript_GetFollowerApproval(unsigned int key)
{
    ECBase::ECDynArray<PartyMemberApproval*> list(*approval.GetValueAddress());
    PartyMemberApproval** first = static_cast<PartyMemberApproval** volatile&>(list.RawFirstRef());
    unsigned int count;
    if (!first)
        count = 0;
    else
        count = (unsigned int)(list.RawLast() - first);
    unsigned int i = 0;
    while (i < count) {
        PartyMemberApproval* p = *(first && i < (unsigned int)(list.RawLast() - first)
            ? first + (i < (unsigned int)(list.RawLast() - first) ? i : 0)
            : &ECBase::ECDynArray<PartyMemberApproval*>::s_default);
        if (!p) {
            ++i;
            continue;
        }
        if (p->objectId.Get() == key) {
            int r = p->approval.Get();
            return r;
        }
        ++i;
    }
    return 0;
}
