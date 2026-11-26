#include "SaveLoadProxy.h"
#include "SaveKeyFrameMessage.h"
#include "ECFileAccess/FileAccess.h"  // verified class header (tools/adopt.py)
#include "Gff4/StructReader.h"  // verified class header (tools/adopt.py)
#include "Messages/MessageObserver.h"  // verified class header (tools/adopt.py)
#include "Messages/MessageReceiver.h"
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#include "SmartData/SmartObject.h"
#include "SetSaveLoadModeMessage.h"
#include "MessageRegistry.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECDynArray.h"
#include "ECBase/ECHashMap.h"
#include "ECBase/ECHashParams.h"
#include "SmartData/Attribute.h"
#include "SmartData/IndexedPointerMemberLookup.h"
#include "SmartData/InternalStorage.h"
#include "SmartData/NamedMemberLookup.h"
#include "SmartData/NoMemberLookup.h"
#include "SmartData/ObserverNotification.h"
#include "GameMode.h"
#include "CClientExoApp.h"
#include "LoadExternalSaveMessage.h"  // verified class header (tools/adopt.py)
#include "Messages/Private/MessageHandler.h"  // verified class header (tools/adopt.py)
#include "Messages/Private/MemberFunctionMessageHandler.h"  // verified class header (tools/adopt.py)

class GameModeHolder {
public:
    char pad0[0x24];
    GameMode* mode9;
};

class GameModeController {
public:
    char pad0[0x58];
    GameModeHolder* holder;
    bool HasLoadingRequest();
    bool IsLoading();
};

// Retain this receiver's layout and registration declarations.

inline Messages::Private::MessageHandler::MessageHandler() {}

#undef GetClassInfo
#undef RegisterClass

extern unsigned int DAT_00AF0444;

extern unsigned int DAT_00AF0458;

namespace DateTimeLocalization {
void FormatElapsedTime(int seconds, void* outString);
}

struct HeroInfo;

struct SaveFileInfo;

namespace SmartData {
class AttrSub {
public:
    virtual ~AttrSub();
};
}

namespace SmartData {
class IAttribute;
}


// From src/Save/0x006CB330_SaveLoadProxy_KeyFrameTimer.cpp

// FUNCTION: 0x006CB330
unsigned char SaveLoadProxy::KeyFrameTimer(float dt)
{
    unsigned char r = 0;
    keyFrameSeconds = keyFrameSeconds + dt;
    if (keyFrameSeconds > 0.5f) {
        keyFrameSeconds = 0;
        r = 1;
    }
    return r;
}

// From src/Save/0x006CB370_SaveLoadProxy_HandleMessage_SaveKeyFrameMessage.cpp
// FUNCTION: 0x006CB370
bool SaveLoadProxy::HandleMessage_SaveKeyFrameMessage(const SaveKeyFrameMessage&)
{
    keyFrameSeconds = 0;
    return true;
}

// From src/Save/0x006CB690_SaveLoadProxy_StaticClassInfo.cpp
// FUNCTION: 0x006CB690
DAO_IMPLEMENT_CLASS_INFO(SaveLoadProxy, SmartData::SmartObject::StaticClassInfo())

// From src/Save/0x006CB910_SaveLoadProxy_CanOpenForRead.cpp
// FUNCTION: 0x006CB910
bool SaveLoadProxy::CanOpenForRead(void* path)
{
    ECFileAccess::FileAccess local(path, DAT_00AF0444, DAT_00AF0458, 2);
    return local.handle != (void*)0xffffffff;
}

// From src/Save/0x006CC040_SaveLoadProxy_ReadMetaTimePlayed.cpp
// FUNCTION: 0x006CC040
void __stdcall SaveLoadProxy::ReadMetaTimePlayed(unsigned int s0, unsigned int s1, unsigned int s2, unsigned int s3, void* dest)
{
    unsigned int local_14;
    unsigned int local_10[4];
    local_14 = 0;
    Gff4::StructReader* reader = (Gff4::StructReader*)&s0;
    void* field = reader->GetTemplateView(&local_10[0])->FindFieldById(0x41a1);
    int seconds = reader->ReadDword((unsigned int*)field, &local_14);
    DateTimeLocalization::FormatElapsedTime(seconds, dest);
}

// From src/Save/0x006D02C0_SaveLoadProxy_SaveLoadProxy.cpp
// FUNCTION: 0x006D02C0
SaveLoadProxy::~SaveLoadProxy()
{
    ClearSaves();
    ClearHeroList();
}

// From src/Save/0x006D0420_SaveLoadProxy_GetClassInfo.cpp
// FUNCTION: 0x006D0420
Messages::ClassInfo* SaveLoadProxy::GetClassInfo()
{
    return StaticClassInfo();
}

// From src/Save/0x006D06B0_SaveLoadProxy_Clone.cpp
// FUNCTION: 0x006D06B0
SmartData::SmartObject* SaveLoadProxy::Clone()
{
    return new SaveLoadProxy(*this);
}

// From src/Save/0x006D15D0_SaveLoadProxy_ChooseHeroAndRefreshSaves.cpp
// FUNCTION: 0x006D15D0
void SaveLoadProxy::ChooseHeroAndRefreshSaves()
{
    ChooseHero();
    RefreshSaves();
}

// From src/Save/0x006D1C40_SaveLoadProxy_HandleMessage_SetSaveLoadModeMessage.cpp
// FUNCTION: 0x006D1C40
bool SaveLoadProxy::HandleMessage_SetSaveLoadModeMessage(const SetSaveLoadModeMessage& message)
{
    SetMode(message.unk4);
    return true;
}

// From src/Save/0x006D2180_SaveLoadProxy_RegisterMessageHandlers.cpp
// FUNCTION: 0x006D2180
void SaveLoadProxy::RegisterMessageHandlers()
{
    SaveLoadProxy* self = (SaveLoadProxy*)MessageRegistry::Get();
    self->RegisterHandler_SetSaveLoadModeMessage();
    self = (SaveLoadProxy*)MessageRegistry::Get();
    self->RegisterHandler_SaveGameMessage();
    self = (SaveLoadProxy*)MessageRegistry::Get();
    self->RegisterHandler_LoadGameMessage();
    self = (SaveLoadProxy*)MessageRegistry::Get();
    self->RegisterHandler_ResumeGameMessage();
    self = (SaveLoadProxy*)MessageRegistry::Get();
    self->RegisterHandler_LoadExternalSaveMessage();
    self = (SaveLoadProxy*)MessageRegistry::Get();
    self->RegisterHandler_DeleteSaveGameMessage();
    self = (SaveLoadProxy*)MessageRegistry::Get();
    self->RegisterHandler_SaveKeyFrameMessage();
    self = (SaveLoadProxy*)MessageRegistry::Get();
    self->RegisterHandler_RefreshHeroesMessage();
    self = (SaveLoadProxy*)MessageRegistry::Get();
    self->RegisterHandler_RefreshHeroesForImportMessage();
    self = (SaveLoadProxy*)MessageRegistry::Get();
    self->RegisterHandler_SelectHeroMessage();
    self = (SaveLoadProxy*)MessageRegistry::Get();
    self->RegisterHandler_DeleteHeroMessage();
}

// From src/Save/0x006CB740_SaveLoadProxy_CanSaveOrLoad.cpp
// FUNCTION: 0x006CB740
bool SaveLoadProxy::CanSaveOrLoad()
{
    bool result = false;
    GameModeController* gmc = g_clientExoApp->gameModeController;
    if (gmc != 0) {
        if (!gmc->HasLoadingRequest()) {
            if (!gmc->IsLoading()) {
                result = true;
            } else {
                GameMode* m = gmc->holder->mode9;
                if (m != 0) {
                    short k = m->GetLoadKind();
                    if (k != 2 && k != 3) {
                        result = true;
                    }
                }
            }
        }
    }
    return result;
}

// From src/Save/0x006CBD70_SaveLoadProxy_RegisterHandler_LoadExternalSaveMessage.cpp
// FUNCTION: 0x006CBD70
void SaveLoadProxy::RegisterHandler_LoadExternalSaveMessage() {
    typedef Messages::Private::MemberFunctionMessageHandler<SaveLoadProxy, LoadExternalSaveMessage, &SaveLoadProxy::HandleMessage_LoadExternalSaveMessage> Handler;
    Handler* h = (Handler*)::operator new(0x10);
    if (h != 0) {
        h->Handler::MemberFunctionMessageHandler();
        struct MemberPointer { void* fn; int adj; } v;
        bool (SaveLoadProxy::*pm)(const LoadExternalSaveMessage&) = &SaveLoadProxy::HandleMessage_LoadExternalSaveMessage;
        v.fn = *(void**)&pm;
        v.adj = 0;
        *reinterpret_cast<MemberPointer*>(&h->handlerFn) = v;
    } else {
        h = 0;
    }
    if ((LoadExternalSaveMessage::GetType::s_guard & 1) == 0) {
        LoadExternalSaveMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        LoadExternalSaveMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)->Register((unsigned int*)SaveLoadProxy::StaticClassInfo(), (unsigned int*)&LoadExternalSaveMessage::s_classInfo, (unsigned int)h);
}
