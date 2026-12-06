// The original translation unit of the object 0x006FFB00..0x00702490 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/WorldPCH.h"
#include "dao_vc8_intrin.h"
#include <windows.h>
#undef GetObject
#include <string.h>
#include <xmmintrin.h>
#include "MapObject.h"
#include "WorldMap.h"
#include "MessageRegistry.h"
#include "Messages/MessageObserver.h"
#include "Messages/Observer.h"
#include "Messages/MessageReceiver.h"
#include "Messages/Private/MessageHandler.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "Messages/MessageFactoryRegistry.h"
#include "SmartData/TokenManager.h"
#include "WorldMapClosedMessage.h"
#include "WorldMapPreTransitionMessage.h"
#include "WorldMapSwapMapsMessage.h"
#include "MapLocation.h"
#include "CClientExoApp.h"
#include "GameModeController.h"
#include "SetFullScreenGUIMessage.h"
#include "HideGUIScreenMessage.h"
#include "CCModule.h"
#include "CCArea.h"
#include "CScriptEvent.h"
#include "AIMaster.h"
#include "IGUISystem.h"
#include "GUI/GUIScene.h"
#include "EC/WorldTimer.h"
#include "ArrivalPoint.h"
#include "VC8VectorAccess.h"
#include "Gff4/BlockRef.h"
#include "Core/Vector.h"
#include "ECResMan/ResMan.h"
#include "ECResMan/NameList.h"
#include "Resources.h"
#include "Messages/DataStream.h"
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "CAppearance.h"
#include "CCCombatData.h"
#include "CCCreature.h"
#include "CCCreatureStats.h"
#include "CCPlayer.h"
#include "CGameEffect.h"
#include "CItem.h"
#include "CCItem.h"
#include "CommandParameterBlock.h"
#include "CRules.h"
#include "CScriptLocation.h"
#include "Command.h"
#include "CooldownEntry.h"
#include "CooldownManager.h"
#include "CreatureAbilities.h"
#include "EclipseGame.h"
#include "Equipment.h"
#include "GUI/GUILoading.h"
#include "OnlineFeatures.h"
#include "QuickslotEntry.h"
#include "ScriptVariableTable.h"
#include "SlotItemLocation.h"
#include "SmartData/Attribute.h"
#include "CCParty.h"
#include "CVirtualMachine.h"
#include "ClientScriptCommand.h"
#include "Math/PointUA4f.h"
#include "GroupHostility.h"
#include "Journal.h"
#include "ArmyControl.h"
#include "CAmbientDialogManager.h"
#include "CGameObject.h"
#include "SaveSchema.h"
#include "Endian.h"
#include "Gff4/Field.h"
#include "Gff4/Template.h"
#include "Gff4/TypeWord.h"
#include "Gff4/Block.h"
#include "Gff4/TemplateView.h"
#include "Gff4/File.h"
#include "Gff4/RootedFile.h"
#include "StringTable.h"
#include "Gff4/FieldIds.h"
#include "ScriptCommand.h"
#include "CCAreaOfEffectObject.h"
#include "CResGFF.h"
#include "SEffectsHolder.h"

// Defined in src/Game/CCCreatureTextHelpers.cpp (0x006BFB00) and src/Data/FreeFunctions.cpp (0x004A1CA0).
template <> ECBase::ECString SmartData::Attribute<MapObject *, SmartData::PointerMemberLookup>::GetText();
template <> ECBase::ECString SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup>::GetText();
#include "VisualEffectParams.h"
#include "Math/VectorUA4f.h"
#include "Game/ScriptConstants.h"

Messages::ClassInfo WorldMap::s_classInfo = {-1, 0};

#pragma intrinsic(_ReadWriteBarrier)

extern ECBase::ECString g_emptyString;

extern const unsigned int DAT_00AF046C;

// The exe calls empty out of line (0x0086BEE0, folded across pointer element types).
template __declspec(noinline) bool std::vector<MapObject *>::empty() const;

// the name list's cursor is built by a call (0x005389F0); none of the cursor
// calls lets the cursor's address escape
template __declspec(noinline) __declspec(noalias) std::pair<std::list<ECBase::ECString>::iterator, bool>::pair();

template <> __declspec(noalias) ECBase::ECString *ECBase::ECList<ECBase::ECString>::GetFirst(Cursor *cursor);

template <> __declspec(noalias) ECBase::ECString *ECBase::ECList<ECBase::ECString>::GetNext_0xC(Cursor *cursor);

inline Messages::Private::MessageHandler::MessageHandler()
{
}

template <>
inline __declspec(noinline) MapObject **SmartData::Attribute<MapObject *,
                                                             SmartData::PointerMemberLookup>::GetValueAddress()
{
    return &this->value;
}

static __forceinline MapObject *&MapRef(SmartData::Attribute<MapObject *, SmartData::PointerMemberLookup> &a)
{
    return *a.GetValueAddress();
}

Messages::ClassInfo WorldMapClosedMessage::s_classInfo = {-1, 0};

unsigned int WorldMapClosedMessage::GetType::s_guard;

Messages::ClassInfo WorldMapPreTransitionMessage::s_classInfo = {-1, 0};

unsigned int WorldMapPreTransitionMessage::GetType::s_guard;

Messages::ClassInfo WorldMapSwapMapsMessage::s_classInfo = {-1, 0};

unsigned int WorldMapSwapMapsMessage::GetType::s_guard;

extern const int DAT_00B5940C;

extern CRules *g_rules;

template __declspec(noinline) CScriptEvent::ResourceName *ECBase::ECDynArray<CScriptEvent::ResourceName>::GetOrDefault(
    unsigned int);

template __declspec(noinline) void std::vector<CScriptEvent::ResourceName>::resize(size_type);

bool IsLogSuppressed();

static __forceinline void AddFieldInline(Gff4::Template &t, unsigned int id, unsigned int value)
{
    t.AddField(id, Gff4::FieldType(value));
}

namespace
{
enum FieldTypeCode
{
    kFieldTypeUint32 = 4,
    kFieldTypeString = 14
};
} // namespace

// FUNCTION: 0x006FFB00
void WorldMap::ForScript_SetWorldMapGuiStatus(int value)
{
    guiStatus.Set(value);
}

// FUNCTION: 0x006FFB20
bool WorldMap::IsTravelInProgress()
{
    return transitionBegun;
}

// From
// src/Messaging/0x006FFB30_HideGUIScreenMessage_HideGUIScreenMessage_FromName.cpp
// FUNCTION: 0x006FFB30
HideGUIScreenMessage::HideGUIScreenMessage(const ECBase::ECString &screenName) : screenNameStr(screenName)
{
}

// From src/Messaging/0x006FFB90_HideGUIScreenMessage_GetType.cpp
// FUNCTION: 0x006FFB90
void *HideGUIScreenMessage::GetType()
{
    if ((HideGUIScreenMessage::GetType::s_guard & 1) == 0)
    {
        HideGUIScreenMessage::GetType::s_guard = HideGUIScreenMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x006FFBD0_HideGUIScreenMessage_InitType.cpp
// FUNCTION: 0x006FFBD0
void HideGUIScreenMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if (s_classInfo.id == -1 && (Messages::GameMessage::GetType::s_guard & 1) == 0)
    {
        Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From
// src/Messaging/0x006FFC30_HideGUIScreenMessage_HideGUIScreenMessage_constHideGUIScreenMessage.cpp
// FUNCTION: 0x006FFC30
HideGUIScreenMessage::HideGUIScreenMessage(const HideGUIScreenMessage &other)
    : Messages::GameMessage(other), screenNameStr(other.screenNameStr)
{
}

// From src/Messaging/0x006FFCA0_WorldMapClosedMessage_GetType.cpp
// FUNCTION: 0x006FFCA0
void *WorldMapClosedMessage::GetType()
{
    if ((WorldMapClosedMessage::GetType::s_guard & 1) == 0)
    {
        WorldMapClosedMessage::GetType::s_guard = WorldMapClosedMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x006FFCE0_WorldMapClosedMessage_InitType.cpp
// FUNCTION: 0x006FFCE0
void WorldMapClosedMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if (s_classInfo.id == -1 && (Messages::GameMessage::GetType::s_guard & 1) == 0)
    {
        Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x006FFD40_WorldMapPreTransitionMessage_GetType.cpp
// FUNCTION: 0x006FFD40
void *WorldMapPreTransitionMessage::GetType()
{
    if ((WorldMapPreTransitionMessage::GetType::s_guard & 1) == 0)
    {
        WorldMapPreTransitionMessage::GetType::s_guard = WorldMapPreTransitionMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x006FFD80_WorldMapPreTransitionMessage_InitType.cpp
// FUNCTION: 0x006FFD80
void WorldMapPreTransitionMessage::InitType()
{
    if ((WorldMapPreTransitionMessage::GetType::s_guard & 1) == 0)
    {
        WorldMapPreTransitionMessage::GetType::s_guard = WorldMapPreTransitionMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if (s_classInfo.id == -1 && (Messages::GameMessage::GetType::s_guard & 1) == 0)
    {
        Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x006FFDE0_WorldMapSwapMapsMessage_GetType.cpp
// FUNCTION: 0x006FFDE0
void *WorldMapSwapMapsMessage::GetType()
{
    if ((WorldMapSwapMapsMessage::GetType::s_guard & 1) == 0)
    {
        WorldMapSwapMapsMessage::GetType::s_guard = WorldMapSwapMapsMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x006FFE20_WorldMapSwapMapsMessage_InitType.cpp
// FUNCTION: 0x006FFE20
void WorldMapSwapMapsMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((s_classInfo.id == -1) && ((Messages::GameMessage::GetType::s_guard & 1) == 0))
    {
        Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x006FFE80_WorldMapPreTransitionMessage_Create.cpp
// FUNCTION: 0x006FFE80
Messages::Message *WorldMapPreTransitionMessage::Create()
{
    return new WorldMapPreTransitionMessage();
}

// From src/World/0x006FFEE0_WorldMap_StaticClassInfo.cpp
// FUNCTION: 0x006FFEE0
// Inline linkage keeps VC8 from propagating the callee's register usage into
// RegisterClass 0x00701620.
inline __declspec(noinline) Messages::ClassInfo *WorldMap::StaticClassInfo()
{
    DAO_CLASS_INFO_BODY(SmartData::SmartObject::StaticClassInfo())
}

// FUNCTION: 0x006FFF40
void WorldMap::ForScript_OpenPrimaryWorldMap()
{
    SetFullScreenGUIMessage message(L"WorldMap");
    Messages::MessageReceiver *receiver = g_clientExoApp->gameModeController;
    Messages::Send(&message, receiver);
}

// FUNCTION: 0x006FFFF0
void WorldMap::ForScript_ClosePrimaryWorldMap()
{
    HideGUIScreenMessage message(L"WorldMap");
    Messages::MessageReceiver *receiver = g_clientExoApp->gameModeController;
    Messages::Send(&message, receiver);
}

// FUNCTION: 0x007000A0
void WorldMap::ForScript_OpenFadeMap()
{
    SetFullScreenGUIMessage msg(L"FadeMap");
    void *mode = g_clientExoApp->gameModeController;
    Messages::Send(&msg, static_cast<Messages::MessageReceiver *>(mode));
}

// FUNCTION: 0x00700150
int WorldMap::GetGuiStatus()
{
    return guiStatus.Get();
}

// From src/World/0x00700160_WorldMap_GetTravelState.cpp
// FUNCTION: 0x00700160
int WorldMap::GetTravelState()
{
    return guiTravelStatus.Get();
}

// From src/Messaging/0x00700170_HideGUIScreenMessage_Clone.cpp
// FUNCTION: 0x00700170
void *HideGUIScreenMessage::Clone()
{
    return new HideGUIScreenMessage(*this);
}

// From src/Messaging/0x007001E0_HideGUIScreenMessage_GetName.cpp
// FUNCTION: 0x007001E0
void *HideGUIScreenMessage::GetName()
{
    static ECBase::ECString s_name(L"HideGUIScreenMessage");
    return &s_name;
}

// From src/Messaging/0x00700250_WorldMapClosedMessage_Clone.cpp
// FUNCTION: 0x00700250
void *WorldMapClosedMessage::Clone()
{
    return new WorldMapClosedMessage(*this);
}

// From src/Messaging/0x007002C0_WorldMapClosedMessage_GetName.cpp
// FUNCTION: 0x007002C0
void *WorldMapClosedMessage::GetName()
{
    static ECBase::ECString s_name(L"WorldMapClosedMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void WorldMapClosedMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void WorldMapClosedMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void WorldMapClosedMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void WorldMapClosedMessage::vf20(int, int, int, int)
{
}

// Read: the exe folds this body with Messages::Message::Read_* (0x007749C0)
void WorldMapClosedMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadUInt32(&value);
}

// From src/Messaging/0x00700330_WorldMapPreTransitionMessage_Clone.cpp
// FUNCTION: 0x00700330
void *WorldMapPreTransitionMessage::Clone()
{
    return new WorldMapPreTransitionMessage(*this);
}

// From src/Messaging/0x007003A0_WorldMapPreTransitionMessage_GetName.cpp
// FUNCTION: 0x007003A0
void *WorldMapPreTransitionMessage::GetName()
{
    static ECBase::ECString s_name(L"WorldMapPreTransitionMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void WorldMapPreTransitionMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void WorldMapPreTransitionMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void WorldMapPreTransitionMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void WorldMapPreTransitionMessage::vf20(int, int, int, int)
{
}

// From src/Messaging/0x00700410_WorldMapSwapMapsMessage_Clone.cpp
// FUNCTION: 0x00700410
void *WorldMapSwapMapsMessage::Clone()
{
    return new WorldMapSwapMapsMessage(*this);
}

// From src/Messaging/0x00700480_WorldMapSwapMapsMessage_GetName.cpp
// FUNCTION: 0x00700480
void *WorldMapSwapMapsMessage::GetName()
{
    static ECBase::ECString s_name(L"WorldMapSwapMapsMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void WorldMapSwapMapsMessage::Read(void *)
{
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void WorldMapSwapMapsMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void WorldMapSwapMapsMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void WorldMapSwapMapsMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void WorldMapSwapMapsMessage::vf20(int, int, int, int)
{
}

// From src/World/0x00700610_WorldMap_HandleMessage_WorldMapClosedMessage.cpp
// FUNCTION: 0x00700610
bool WorldMap::HandleMessage_WorldMapClosedMessage(WorldMapClosedMessage *message)
{
    transitionBegun = 0;
    *guiTravelStatus.GetValueAddress() = 0;
    guiTravelStatus.NotifyObservers();
    CCModule *mod = g_clientExoApp->GetModule();
    unsigned int pv = mod->CGameObject_data.Get();
    CScriptEvent *ev = new CScriptEvent();
    ev->creator = pv;
    ev->type = 0x4b;
    ev->SetInteger(0, message->value);
    g_clientExoApp->aiMaster->DeliverNow(pv, pv, 10, ev);
    return true;
}

// From src/World/0x007006F0_WorldMap_RaiseBeginTravelEvent.cpp
// FUNCTION: 0x007006F0
void WorldMap::RaiseBeginTravelEvent(void *fromLocation, void *toLocation)
{
    MapLocation *from = (MapLocation *)fromLocation;
    MapLocation *to = (MapLocation *)toLocation;
    CCModule *mod = g_clientExoApp->GetModule();
    unsigned int pv2 = mod->CGameObject_data.Get();
    CScriptEvent *ev = new CScriptEvent();
    ev->type = 0x5b;
    ev->target = pv2;
    ev->SetString(0, from->areaTag.GetValueAddress());
    ev->SetString(1, to->areaTag.GetValueAddress());
    ev->SetString(2, to->waypointOverride.GetValueAddress());
    ev->SetInteger(0, from->terrain);
    ev->SetInteger(1, to->terrain);
    ev->SetObject(0, from->CGameObject_data.Get());
    unsigned int mapId = to->ownerMapId;
    MapObject *obj = (MapObject *)g_clientExoApp->GetMapObjectById(mapId);
    if (obj != 0)
    {
        ev->SetInteger(2, obj->type.Get());
    }
    CClientExoApp *app = g_clientExoApp;
    app->aiMaster->DeliverNow(pv2, pv2, 10, ev);
}

// From src/World/0x00700830_WorldMap_RaisePreTransitionEvent.cpp
// FUNCTION: 0x00700830
void WorldMap::RaisePreTransitionEvent()
{
    CCModule *module = g_clientExoApp->GetModule();
    SmartData::Attribute<unsigned int> *attr = &module->CGameObject_data;
    unsigned int target = attr->Get();
    CScriptEvent *ev = new CScriptEvent();
    ev->type = 0x5c;
    ev->target = target;
    g_clientExoApp->aiMaster->DeliverNow(target, target, 10, ev);
}

// From src/World/0x007008D0_WorldMap_RaisePostTransitionEvent.cpp
// FUNCTION: 0x007008D0
void WorldMap::RaisePostTransitionEvent()
{
    CCModule *module = g_clientExoApp->GetModule();
    unsigned int target = module->CGameObject_data.Get();
    CScriptEvent *ev = new CScriptEvent();
    ev->type = 0x67;
    ev->target = target;
    int a;
    unsigned int b;
    g_clientExoApp->worldTimer->WorldTime(&a, &b);
    g_clientExoApp->GetModule()->EventHandler(10, target, (void **)(ev), a, b);
}

// From src/World/0x00700990_WorldMap_StartTravelling.cpp
// FUNCTION: 0x00700990
void WorldMap::StartTravelling(const ECBase::ECString &area, const ECBase::ECString &waypoint, void *startPin)
{
    encounterArea = area;
    encounterWaypoint = waypoint;
    bool buildPath = encounterArea.size() != 0 && encounterWaypoint.size() != 0;
    MapRef(primaryMap)->BuildTravelPath(lastClickedPinIndex.Get(), buildPath, startPin);
    primaryMap.NotifyObservers();
    unsigned int *st = guiTravelStatus.GetValueAddress();
    if (buildPath)
    {
        _ReadWriteBarrier();
        *st = 1;
    }
    else
    {
        *st = 2;
    }
    guiTravelStatus.NotifyObservers();
    IGUISystem *guiSystem = g_clientExoApp->guiSystem;
    GUI::GUIScene *ui = guiSystem->Scene(0x10);
    if (!ui->shown)
    {
        ForScript_OpenPrimaryWorldMap();
    }
}

// From
// src/Scripting/0x00700A60_WorldMap_ForScript_WorldMapCompleteRandomEncounter.cpp
// FUNCTION: 0x00700A60
void WorldMap::ForScript_WorldMapCompleteRandomEncounter()
{
    *guiTravelStatus.GetValueAddress() = 2;
    guiTravelStatus.NotifyObservers();
    ForScript_OpenPrimaryWorldMap();
}

// From src/World/0x00700A90_WorldMap_RefreshPlayerPins.cpp
// FUNCTION: 0x00700A90
void WorldMap::RefreshPlayerPins()
{
    CCArea *area = g_clientExoApp->GetModule()->CurrentArea();
    if (area)
    {
        const ECBase::ECString &tag = area->tag;
        if (primaryMap.Get())
        {
            MapRef(primaryMap)->SetPlayerLocationByArea(tag);
            primaryMap.NotifyObservers();
        }
        if (secondaryMap.Get())
        {
            MapRef(secondaryMap)->SetPlayerLocationByArea(tag);
            secondaryMap.NotifyObservers();
        }
    }
}

static __forceinline MessageRegistry *AsMessageRegistry(WorldMap *self)
{
    return reinterpret_cast<MessageRegistry *>(self);
}

static __forceinline const ECBase::ECString &AsStringArg(const unsigned int &slot)
{
    return *reinterpret_cast<const ECBase::ECString *>(&slot);
}

// From src/World/0x00700B10_WorldMap_RegisterHandler_WorldMapClosedMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<WorldMap, WorldMapClosedMessage, &WorldMap::HandleMessage>
    Handler_0x00700B10;

template <> inline Handler_0x00700B10::MemberFunctionMessageHandler()
{
    SetHandlerFn(&WorldMap::HandleMessage_WorldMapClosedMessage);
}

// FUNCTION: 0x00700B10
void WorldMap::RegisterHandler_WorldMapClosedMessage()
{
    Handler_0x00700B10 *h = new Handler_0x00700B10();
    if ((WorldMapClosedMessage::GetType::s_guard & 1) == 0)
    {
        WorldMapClosedMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        WorldMapClosedMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    AsMessageRegistry(this)->Register(StaticClassInfo(), &WorldMapClosedMessage::s_classInfo, h);
}

// From
// src/World/0x00700B90_WorldMap_HandleMessage_WorldMapPreTransitionMessage.cpp
// FUNCTION: 0x00700B90
bool WorldMap::HandleMessage_WorldMapPreTransitionMessage(WorldMapPreTransitionMessage *message)
{
    transitionBegun = 1;
    if (guiTravelStatus.Get() == 1)
    {
        ArrivalPoint local;
        local.areaTag = encounterArea;
        local.waypointTag = encounterWaypoint;
        if (g_clientExoApp->GetModule() == 0 || !g_clientExoApp->GetModule()->ForScript_DoAreaTransition(&local))
        {
            ForScript_WorldMapCompleteRandomEncounter();
        }
    }
    else
    {
        if (guiTravelStatus.Get() == 2)
        {
            RaisePreTransitionEvent();
        }
    }
    return true;
}

// From src/World/0x00700CA0_WorldMap_BeginTravelFromAreaTransition.cpp
// FUNCTION: 0x00700CA0
void WorldMap::BeginTravelFromAreaTransition(void *param_1, unsigned int param_2)
{
    void *fromLocation;
    void *toLocation;
    if (primaryMap.Get() != 0)
    {
        MapLocation loc(0xffffffff);
        fromLocation = primaryMap.Get()->FindPinByString(param_1);
        toLocation = primaryMap.Get()->PinAt(param_2);
        if (fromLocation == 0)
        {
            fromLocation = &loc;
        }
        if (toLocation != 0)
        {
            RaiseBeginTravelEvent(fromLocation, toLocation);
        }
    }
}

// FUNCTION: 0x00700D80
void WorldMap::ForScript_SetWorldMapPrimary(unsigned int id)
{
    primaryMap.Set(static_cast<MapObject *>(g_clientExoApp->GetMapObjectById(id)));
    RefreshPlayerPins();
}

// From src/Scripting/0x00700DB0_WorldMap_ForScript_SetWorldMapSecondary.cpp
// FUNCTION: 0x00700DB0
void WorldMap::ForScript_SetWorldMapSecondary(int id)
{
    if (id != -1)
    {
        secondaryMap.Set((MapObject *)g_clientExoApp->GetMapObjectById(id));
    }
    else
    {
        secondaryMap.Set(0);
    }
    RefreshPlayerPins();
}

// From src/World/0x00700E00_WorldMap_SwapMaps.cpp
// FUNCTION: 0x00700E00
void WorldMap::SwapMaps()
{
    if (primaryMap.Get() != 0)
    {
        if (secondaryMap.Get() != 0)
        {
            unsigned int a = primaryMap.Get()->CGameObject_data.Get();
            unsigned int b = secondaryMap.Get()->CGameObject_data.Get();
            ForScript_SetWorldMapPrimary(b);
            ForScript_SetWorldMapSecondary(a);
        }
    }
}

// From src/World/0x00700E60_WorldMap_ResolveMapConnections.cpp
// FUNCTION: 0x00700E60
void WorldMap::ResolveMapConnections()
{
    for (unsigned int i = 0; i < maps.size(); ++i)
    {
        MapObject **p = (i < maps.size()) ? &VC8VectorFirst(maps)[i] : &ECBase::ECDynArray<MapObject *>::s_default;
        (*p)->ResolveRouteConnections();
    }
}

// From src/World/0x00700EB0_WorldMap_FindMapByName.cpp
// FUNCTION: 0x00700EB0
MapObject *WorldMap::FindMapByName(const ECBase::ECString &name)
{
    MapObject *result = 0;
    for (unsigned int i = 0; i < maps.size(); ++i)
    {
        ECBase::ECString *s = maps[i]->tag.GetValueAddress();
        if (*s == name)
        {
            result = maps[i];
            break;
        }
    }
    return result;
}

// From src/World/0x00700F50_WorldMap_FindLoadedMapByName.cpp
// FUNCTION: 0x00700F50
MapObject *WorldMap::FindLoadedMapByName(ECBase::ECString *name)
{
    MapObject *result = 0;
    for (unsigned int i = 0; i < maps.size(); ++i)
    {
        ECBase::ECString &key = maps[i]->ownResourceName;
        if (key.EqualsNoCase(*name))
        {
            result = maps[i];
            break;
        }
    }
    return result;
}

// From src/World/0x00700FE0_WorldMap_WriteToSave.cpp
// FUNCTION: 0x00700FE0
void WorldMap::WriteToSave(Gff4::BlockRef *saveStruct)
{
    Gff4::BlockRef *save = saveStruct;
    if (saveStruct->block != 0)
    {
        MapObject *secondary;
        MapObject *primary = primaryMap.Get();
        secondary = secondaryMap.Get();
        if (primary)
            save->SetStringById(0x418d, primary->tag.GetValueAddress());
        else
            save->SetStringById(0x418d, &g_emptyString);
        if (secondary)
            save->SetStringById(0x418e, secondary->tag.GetValueAddress());
        else
            save->SetStringById(0x418e, &g_emptyString);

        Gff4::BlockRef list;
        Gff4::BlockRef elem;
        save->GetStructListField(&list, 0x418f);
        if (list.block != 0)
        {
            unsigned count = maps.size();
            list.ResizeList(count);
            unsigned int index = 0;
            if (index < count)
            {
                do
                {
                    list.GetStructListElement(&elem, index);
                    maps[index]->SaveToStruct(&elem);
                    index = index + 1;
                } while (index < count);
            }
        }
        unsigned int value = guiStatus.Get();
        save->SetUInt32(0x4196, &value);
        value = lastClickedPinIndex.Get();
        save->SetUInt32(0x4197, &value);
    }
}

// From src/World/0x00701120_WorldMap_ApplyLoadedMaps.cpp
// FUNCTION: 0x00701120
void WorldMap::ApplyLoadedMaps()
{
    for (unsigned int i = 0; i < maps.size(); ++i)
    {
        MapObject **p = (i < maps.size()) ? &VC8VectorFirst(maps)[i] : &ECBase::ECDynArray<MapObject *>::s_default;
        (*p)->RegisterObjects();
    }
    if (primaryMap.Get())
        ForScript_SetWorldMapPrimary(primaryMap.Get()->CGameObject_data.Get());
    if (secondaryMap.Get())
        ForScript_SetWorldMapSecondary(secondaryMap.Get()->CGameObject_data.Get());
}

// From
// src/World/0x007011C0_WorldMap_RegisterHandler_WorldMapPreTransitionMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<WorldMap, WorldMapPreTransitionMessage,
                                                        &WorldMap::HandleMessage>
    Handler_0x007011C0;

template <> inline Handler_0x007011C0::MemberFunctionMessageHandler()
{
    SetHandlerFn(&WorldMap::HandleMessage_WorldMapPreTransitionMessage);
}

// FUNCTION: 0x007011C0
void WorldMap::RegisterHandler_WorldMapPreTransitionMessage()
{
    Handler_0x007011C0 *h = new Handler_0x007011C0();
    if ((WorldMapPreTransitionMessage::GetType::s_guard & 1) == 0)
    {
        WorldMapPreTransitionMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        WorldMapPreTransitionMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    AsMessageRegistry(this)->Register(StaticClassInfo(), &WorldMapPreTransitionMessage::s_classInfo, h);
}

// From src/World/0x00701240_WorldMap_HandleMessage_WorldMapSwapMapsMessage.cpp
// FUNCTION: 0x00701240
bool WorldMap::HandleMessage_WorldMapSwapMapsMessage(WorldMapSwapMapsMessage *message)
{
    SwapMaps();
    return true;
}

// FUNCTION: 0x00701250
void WorldMap::ReadFromSave(Gff4::BlockRef *saveStruct)
{
    unsigned int vals[3];
    unsigned int index = 0;
    if (saveStruct->block != 0)
    {
        Gff4::BlockRef list;
        saveStruct->GetStructListField(&list, 0x418f);
        if (list.block != 0)
        {
            Gff4::BlockRef elem;
            elem.block = 0;
            elem.blockOffset = 0;
            elem.offset = 0;
            vals[0] = list.GetListCount();
            index = 0;
            if (vals[0] > 0)
                do
                {
                    Gff4::BlockRef tmp;
                    elem = *(Gff4::BlockRef *)list.GetStructListElement(&tmp, index);
                    if (!elem.block)
                    {
                        ++index;
                        continue;
                    }
                    else
                    {
                        vals[2] = 0;
                        ECBase::ECString name = elem.GetStringById(0x4190, AsStringArg(vals[2]));
                        MapObject *m = FindMapByName(name);
                        if (m == 0)
                            goto next;
                        m->LoadFromSave(&elem);
                    }
                next:
                    index++;
                } while (index < vals[0]);
        }
        vals[0] = 0;
        ECBase::ECString primaryName = saveStruct->GetStringById(0x418d, AsStringArg(vals[0]));
        primaryMap.Set(FindMapByName(primaryName));
        vals[2] = 0;
        ECBase::ECString secondaryName = saveStruct->GetStringById(0x418e, AsStringArg(vals[2]));
        secondaryMap.Set(FindMapByName(secondaryName));
        vals[1] = 0;
        guiStatus.Set(saveStruct->GetRawDword(0x4196, &vals[1]));
        vals[1] = 0;
        lastClickedPinIndex.Set(saveStruct->GetRawDword(0x4197, &vals[1]));
    }
}

// From
// src/World/0x007014A0_WorldMap_RegisterHandler_WorldMapSwapMapsMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<WorldMap, WorldMapSwapMapsMessage, &WorldMap::HandleMessage>
    Handler_0x007014A0;

template <> inline Handler_0x007014A0::MemberFunctionMessageHandler()
{
    SetHandlerFn(&WorldMap::HandleMessage_WorldMapSwapMapsMessage);
}

// FUNCTION: 0x007014A0
void WorldMap::RegisterHandler_WorldMapSwapMapsMessage()
{
    Handler_0x007014A0 *h = new Handler_0x007014A0();
    if ((WorldMapSwapMapsMessage::GetType::s_guard & 1) == 0)
    {
        WorldMapSwapMapsMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        WorldMapSwapMapsMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    AsMessageRegistry(this)->Register(StaticClassInfo(), &WorldMapSwapMapsMessage::s_classInfo, h);
}

// FUNCTION: 0x00701520
void WorldMap::RegisterMessageHandlers()
{
    WorldMap *self = (WorldMap *)MessageRegistry::Get();
    self->RegisterHandler_WorldMapClosedMessage();
    self = (WorldMap *)MessageRegistry::Get();
    self->RegisterHandler_WorldMapPreTransitionMessage();
    self = (WorldMap *)MessageRegistry::Get();
    self->RegisterHandler_WorldMapSwapMapsMessage();
}

// From src/World/0x00701550_WorldMap_MergeLoadedMaps.cpp
// FUNCTION: 0x00701550
void WorldMap::MergeLoadedMaps()
{
    for (unsigned int i = 0; i < maps.size(); ++i)
    {
        MapObject *m = maps[i];
        MapObject *key = m;
        MapObject *found = FindLoadedMapByName(&m->parentMapName);
        if (found)
        {
            if (found->parentMapName.size() == 0)
                found->CopyPinsFrom(maps[i]);
            maps.RemoveValue(key);
            delete m;
            --i;
        }
    }
}

// FUNCTION: 0x00701620
void WorldMap::RegisterClass()
{
    if (StaticClassInfo()->id == -1)
    {
        SmartData::SmartObject::RegisterClass();
        WorldMap::RegisterMessageHandlers();
    }
}

// From src/World/0x00701690_WorldMap_WorldMap.cpp
// FUNCTION: 0x00701690
WorldMap::~WorldMap()
{
    maps.DeleteAllVirtual(0);
}

// From src/World/0x007017C0_WorldMap_GetClassInfo.cpp
// FUNCTION: 0x007017C0
Messages::ClassInfo *WorldMap::GetClassInfo()
{
    return StaticClassInfo();
}

// FUNCTION: 0x00701800
WorldMap::WorldMap(const WorldMap &other)
    : SmartData::SmartObject(other), maps(other.maps), primaryMap(other.primaryMap), secondaryMap(other.secondaryMap),
      fadeMap(other.fadeMap), guiStatus(other.guiStatus), guiTravelStatus(other.guiTravelStatus),
      lastClickedPinIndex(other.lastClickedPinIndex), encounterArea(other.encounterArea),
      encounterWaypoint(other.encounterWaypoint), transitionBegun(other.transitionBegun)
{
}

// FUNCTION: 0x00701920
SmartData::SmartObject *WorldMap::Clone()
{
    return new WorldMap(*this);
}

static __forceinline bool ListMapNames(void *names, const ECBase::ECString &prefix, const ECBase::ECString &ext,
                                       void *a3, const ECBase::ECString &filter)
{
    return ECResMan::Manager()->ListNames(names, const_cast<ECBase::ECString *>(&prefix),
                                          const_cast<ECBase::ECString *>(&ext), a3,
                                          const_cast<ECBase::ECString *>(&filter));
}

// FUNCTION: 0x00701990
void WorldMap::LoadMapResources()
{
    if (maps.empty())
    {
        ECResMan::NameList names((ECBase::ECString()));
        ListMapNames(&names, L"", L"MAP", 0, g_emptyString);
        ECResMan::NameList::Cursor it;
        names.GetFirst(&it);
        if (it.second)
        {
            do
            {
                ECBase::ECString &name = *it.first;
                Resources res = Resources::Find(name, DAT_00AF046C);
                if (res.resource == 0)
                    continue;
                MapObject *map = new MapObject(&name);
                map->LoadFromResource(&res);
                maps.push_back(map);
                if (name == "fade_map.map")
                    fadeMap.Set(map);
                names.GetNext_0xC(&it);
            } while (it.second);
        }
    }
    MergeLoadedMaps();
    ResolveMapConnections();
}

namespace Gff4
{
// FUNCTION: 0x00701C10
unsigned int __cdecl DefineWorldMapStruct(RootedFile *schemaBuilder)
{
    unsigned int w = MapObject::SaveTemplate(schemaBuilder);
    Template t(0x444c5257);
    AddFieldInline(t, Gff4::FieldId::SavegameWorldmapPrimaryMap, kFieldTypeString);
    AddFieldInline(t, Gff4::FieldId::SavegameWorldmapSecondaryMap, kFieldTypeString);
    AddFieldInline(t, Gff4::FieldId::SavegameWorldmapMapList, w | 0xc0000000);
    AddFieldInline(t, Gff4::FieldId::SavegameWorldmapGUIStatus, kFieldTypeUint32);
    AddFieldInline(t, Gff4::FieldId::SavegameWorldmapLastPinClicked, kFieldTypeUint32);
    return schemaBuilder->AddTemplate(&t);
}

} // namespace Gff4

// Emitted by WorldMap::WorldMap (0x00701F70).
// FUNCTION: 0x00701D30 MessageFactoryRegistry::RegisterText<WorldMapClosedMessage>
// FUNCTION: 0x00701DF0 MessageFactoryRegistry::RegisterText<WorldMapPreTransitionMessage>
// FUNCTION: 0x00701EB0 MessageFactoryRegistry::RegisterText<WorldMapSwapMapsMessage>

// From src/World/0x00701F70_WorldMap_WorldMap.cpp
static __forceinline void RegWorldMapAttr(WorldMap *self, const ECBase::ECString &name, SmartData::IAttribute *attr)
{
    unsigned int h = Crc32Wide(name.c_str(), (int)name.size());
    static_cast<SmartData::IAttribute *>(self)->AddMember(h, attr);
    static_cast<SmartData::IAttribute *>(self)->SetMemberName(const_cast<ECBase::ECString *>(&name), h);
}

// FUNCTION: 0x00701F70
WorldMap::WorldMap()
    : maps(0), primaryMap(0), secondaryMap(0), fadeMap(0), guiStatus(0), guiTravelStatus(0), lastClickedPinIndex(0)
{
    transitionBegun = 0;
    if (StaticClassInfo()->id == -1)
    {
        SmartData::SmartObject::RegisterClass();
        RegisterMessageHandlers();
    }
    MessageFactoryRegistry::Get()->RegisterText<WorldMapClosedMessage>(L"WorldMapClosedMessage");
    MessageFactoryRegistry::Get()->RegisterText<WorldMapPreTransitionMessage>(L"WorldMapPreTransitionMessage");
    MessageFactoryRegistry::Get()->RegisterText<WorldMapSwapMapsMessage>(L"WorldMapSwapMapsMessage");
    RegWorldMapAttr(this, L"PrimaryMap", &primaryMap);
    RegWorldMapAttr(this, L"SecondaryMap", &secondaryMap);
    RegWorldMapAttr(this, L"FadeMap", &fadeMap);
    RegWorldMapAttr(this, L"GUIStatus", &guiStatus);
    RegWorldMapAttr(this, L"GUITravelStatus", &guiTravelStatus);
    RegWorldMapAttr(this, L"LastClickedPinIndex", &lastClickedPinIndex);
    SmartData::TokenManager::Get()->RegisterToken(L"WorldMap", this);
}

// Stub virtuals the exe shares with identical code (folded by the linker); this unit owns the vftable.
void HideGUIScreenMessage::vf1C(int, int)
{
}

void HideGUIScreenMessage::vf20(int, int, int, int)
{
}

void HideGUIScreenMessage::vf24(int, int)
{
}

void HideGUIScreenMessage::vf28(int)
{
}

// FUNCTION: 0x007023D0
CGameEffect &CGameEffect::operator=(const CGameEffect &source)
{
    const CGameEffect *s = &source;
    CDataArrays::integers = s->CDataArrays::integers;
    CDataArrays::floats = s->CDataArrays::floats;
    CDataArrays::flags = s->CDataArrays::flags;
    CDataArrays::objects = s->CDataArrays::objects;
    CDataArrays::strings = s->CDataArrays::strings;
    CDataArrays::vectors = s->CDataArrays::vectors;
    CDataArrays::quaternions = s->CDataArrays::quaternions;
    id = s->id;
    effectType = s->effectType;
    durationType = s->durationType;
    duration = s->duration;
    elapsed = s->elapsed;
    animation = s->animation;
    animationPriority = s->animationPriority;
    flags = s->flags;
    creatorId = s->creatorId;
    abilityId = s->abilityId;
    invalid = s->invalid;
    syncState = s->syncState;
    started = s->started;
    engineParams.integers = s->engineParams.integers;
    engineParams.floats = s->engineParams.floats;
    engineParams.flags = s->engineParams.flags;
    engineParams.objects = s->engineParams.objects;
    engineParams.strings = s->engineParams.strings;
    engineParams.vectors = s->engineParams.vectors;
    engineParams.quaternions = s->engineParams.quaternions;
    vfxHandle = s->vfxHandle;
    aoeObjectId = s->aoeObjectId;
    return *this;
}

// FUNCTION: 0x00689AD0 SmartData::Attribute<unsigned int,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute<unsigned int,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>
