#include "SaveLoadProxy.h"
#include "SaveKeyFrameMessage.h"
#include "ECFileAccess/FileAccess.h" // verified class header (tools/adopt.py)
#include "Gff4/StructReader.h" // verified class header (tools/adopt.py)
#include "Messages/MessageObserver.h" // verified class header (tools/adopt.py)
#include "Messages/MessageReceiver.h"
#include "ECBase/ECString.h" // verified class header (tools/adopt.py)
#include "SmartData/SmartObject.h"
#include "SetSaveLoadModeMessage.h"
#include "MessageRegistry.h" // verified class header (tools/adopt.py)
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
#include "LoadExternalSaveMessage.h" // verified class header (tools/adopt.py)
#include "Messages/Private/MessageHandler.h" // verified class header (tools/adopt.py)
#include "Messages/Private/MemberFunctionMessageHandler.h" // verified class header (tools/adopt.py)
#include "SaveKeyFrameMessage.h" // verified class header (tools/adopt.py)
#include <string.h>
#include "RefreshHeroesMessage.h"
#include "MessageRegistry.h"
#include "Messages/Private/MessageHandler.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "RefreshHeroesForImportMessage.h"
#include "Messages/Observer.h" // verified class header (tools/adopt.py)
#include "DeleteHeroMessage.h" // verified class header (tools/adopt.py)
#include "ResumeGameMessage.h"
#include "DeleteSaveGameMessage.h"
#include "SelectHeroMessage.h" // verified class header (tools/adopt.py)
#include "SetSaveLoadModeMessage.h" // verified class header (tools/adopt.py)
#include "Messages/Observer.h"
#include "LoadGameMessage.h"
#include "SaveGame.h"
#include "ECFileAccess/FileAccess.h"

class GameModeHolder
{
public:
    char pad0[0x24];
    GameMode* mode9;
};

class GameModeController
{
public:
    char pad0[0x58];
    GameModeHolder* holder;
    bool HasLoadingRequest();
    bool IsLoading();
};

// Retain this receiver's layout and registration declarations.

inline Messages::Private::MessageHandler::MessageHandler() { }

#undef GetClassInfo
#undef RegisterClass

extern unsigned int DAT_00AF0444;

extern unsigned int DAT_00AF0458;

namespace DateTimeLocalization
{
void FormatElapsedTime(int seconds, void* outString);
}

struct HeroInfo;

struct SaveFileInfo;

namespace SmartData
{
class AttrSub
{
public:
    virtual ~AttrSub();
};
}

namespace SmartData
{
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
void __stdcall SaveLoadProxy::ReadMetaTimePlayed(
    unsigned int s0, unsigned int s1, unsigned int s2, unsigned int s3, void* dest)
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
void SaveLoadProxy::RegisterHandler_LoadExternalSaveMessage()
{
    typedef Messages::Private::MemberFunctionMessageHandler<SaveLoadProxy, LoadExternalSaveMessage,
        &SaveLoadProxy::HandleMessage_LoadExternalSaveMessage>
        Handler;
    Handler* h = (Handler*)::operator new(0x10);
    if (h != 0) {
        h->Handler::MemberFunctionMessageHandler();
        struct MemberPointer {
            void* fn;
            int adj;
        } v;
        bool (SaveLoadProxy::*pm)(const LoadExternalSaveMessage&)
            = &SaveLoadProxy::HandleMessage_LoadExternalSaveMessage;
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
    ((MessageRegistry*)this)
        ->Register((unsigned int*)SaveLoadProxy::StaticClassInfo(),
            (unsigned int*)&LoadExternalSaveMessage::s_classInfo, (unsigned int)h);
}

// From src/Save/0x006CBDF0_SaveLoadProxy_RegisterHandler_SaveKeyFrameMessage.cpp
// The shared receiver declaration supplies the overloads. Add this file's
// registration declarations at the start of SaveLoadProxy's public section.

// FUNCTION: 0x006CBDF0
void SaveLoadProxy::RegisterHandler_SaveKeyFrameMessage()
{
    typedef Messages::Private::MemberFunctionMessageHandler<SaveLoadProxy, SaveKeyFrameMessage,
        &SaveLoadProxy::HandleMessage>
        Handler_0x006CBDF0;
    Handler_0x006CBDF0* h = (Handler_0x006CBDF0*)::operator new(0x10);
    if (h != 0) {
        h->Handler_0x006CBDF0::MemberFunctionMessageHandler();
        bool (SaveLoadProxy::*pm)(const SaveKeyFrameMessage&) = &SaveLoadProxy::HandleMessage;
        memcpy(&h->handlerFn, &pm, sizeof(pm));
    } else {
        h = 0;
    }
    if ((SaveKeyFrameMessage::GetType::s_guard & 1) == 0) {
        SaveKeyFrameMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        SaveKeyFrameMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)
        ->Register((unsigned int*)SaveLoadProxy::StaticClassInfo(), (unsigned int*)&SaveKeyFrameMessage::s_classInfo,
            (unsigned int)h);
}

// From src/Save/0x006D1430_SaveLoadProxy_RegisterHandler_RefreshHeroesMessage.cpp
// The callback catalog supplies only the receiver overloads.

// FUNCTION: 0x006D1430
void SaveLoadProxy::RegisterHandler_RefreshHeroesMessage()
{
    typedef Messages::Private::MemberFunctionMessageHandler<SaveLoadProxy, RefreshHeroesMessage,
        &SaveLoadProxy::HandleMessage>
        Handler_0x006D1430;
    Handler_0x006D1430* h = (Handler_0x006D1430*)::operator new(0x10);
    if (h != 0) {
        h->Handler_0x006D1430::MemberFunctionMessageHandler();
        typedef bool (SaveLoadProxy::*Method)(const RefreshHeroesMessage&);
        Method pm = &SaveLoadProxy::HandleMessage;
        *reinterpret_cast<Method*>(&h->handlerFn) = pm;

    } else {
        h = 0;
    }
    if ((RefreshHeroesMessage::GetType::s_guard & 1) == 0) {
        RefreshHeroesMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        RefreshHeroesMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)
        ->Register((unsigned int*)SaveLoadProxy::StaticClassInfo(), (unsigned int*)&RefreshHeroesMessage::s_classInfo,
            (unsigned int)h);
}

// From src/Save/0x006D14B0_SaveLoadProxy_RegisterHandler_RefreshHeroesForImportMessage.cpp
// Preserve the proxy layout while using the shared callback declarations.

extern int DAT_00c1d264;

// FUNCTION: 0x006D14B0
void SaveLoadProxy::RegisterHandler_RefreshHeroesForImportMessage()
{
    typedef Messages::Private::MemberFunctionMessageHandler<SaveLoadProxy, RefreshHeroesForImportMessage,
        &SaveLoadProxy::HandleMessage_RefreshHeroesForImportMessage>
        Handler_0x006D14B0;
    Handler_0x006D14B0* h = (Handler_0x006D14B0*)::operator new(0x10);
    if (h != 0) {
        h->Handler_0x006D14B0::MemberFunctionMessageHandler();
        typedef bool (SaveLoadProxy::*Method)(const RefreshHeroesForImportMessage&);
        Method pm = &SaveLoadProxy::HandleMessage_RefreshHeroesForImportMessage;
        *reinterpret_cast<Method*>(&h->handlerFn) = pm;
    } else {
        h = 0;
    }
    if ((RefreshHeroesForImportMessage::GetType::s_guard & 1) == 0) {
        RefreshHeroesForImportMessage::GetType::s_guard |= 1;
        if ((DAT_00c1d264 & 1) == 0) {
            DAT_00c1d264 |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        RefreshHeroesForImportMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)
        ->Register((unsigned int*)SaveLoadProxy::StaticClassInfo(),
            (unsigned int*)&RefreshHeroesForImportMessage::s_classInfo, (unsigned int)h);
}

// From src/Save/0x006D1530_SaveLoadProxy_RegisterHandler_DeleteHeroMessage.cpp
class SaveLoadProxyBase
{
public:
    virtual ~SaveLoadProxyBase() { }
    int unk4;
};

// Extend the receiver declaration supplied by the verified handler header.

namespace Messages
{
class MessageRegistry
{
public:
    void Register(void* info, ClassInfo* classInfo, void* handler);
};
}

typedef Messages::Private::MemberFunctionMessageHandler<SaveLoadProxy, DeleteHeroMessage, &SaveLoadProxy::HandleMessage>
    DeleteHeroHandler;
typedef bool (SaveLoadProxy::*DeleteHeroMethod)(const DeleteHeroMessage&);
template <> inline DeleteHeroHandler::MemberFunctionMessageHandler()
{
    DeleteHeroMethod fn = &SaveLoadProxy::HandleMessage_DeleteHeroMessage;
    *reinterpret_cast<DeleteHeroMethod*>(&handlerFn) = fn;
}

// FUNCTION: 0x006D1530
void SaveLoadProxy::RegisterHandler_DeleteHeroMessage()
{
    DeleteHeroHandler* h = new DeleteHeroHandler();
    if ((DeleteHeroMessage::GetType::s_guard & 1) == 0) {
        DeleteHeroMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        DeleteHeroMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((Messages::MessageRegistry*)this)->Register(SaveLoadProxy::StaticClassInfo(), &DeleteHeroMessage::s_classInfo, h);
}

// From src/Save/0x006D1AC0_SaveLoadProxy_RegisterHandler_ResumeGameMessage.cpp
// Declare the executable's nested initialization guard without adding object fields.

// FUNCTION: 0x006D1AC0
void SaveLoadProxy::RegisterHandler_ResumeGameMessage()
{
    typedef Messages::Private::MemberFunctionMessageHandler<SaveLoadProxy, ResumeGameMessage,
        &SaveLoadProxy::HandleMessage_ResumeGameMessage>
        Handler_0x006D1AC0;
    Handler_0x006D1AC0* h = (Handler_0x006D1AC0*)::operator new(0x10);
    if (h != 0) {
        h->Handler_0x006D1AC0::MemberFunctionMessageHandler();
        struct Target {
            void* fn;
            int adj;
        } v;
        bool (SaveLoadProxy::*pm)(const ResumeGameMessage&) = &SaveLoadProxy::HandleMessage_ResumeGameMessage;
        v.fn = *(void**)&pm;
        v.adj = 0;
        *reinterpret_cast<Target*>(&h->handlerFn) = v;
    } else {
        h = 0;
    }
    if ((ResumeGameMessage::GetType::s_guard & 1) == 0) {
        ResumeGameMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        ResumeGameMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)
        ->Register((unsigned int*)SaveLoadProxy::StaticClassInfo(), (unsigned int*)&ResumeGameMessage::s_classInfo,
            (unsigned int)h);
}

// From src/Save/0x006D1B40_SaveLoadProxy_RegisterHandler_DeleteSaveGameMessage.cpp
// Add this translation unit's declarations to the header's receiver catalog.

// FUNCTION: 0x006D1B40
void SaveLoadProxy::RegisterHandler_DeleteSaveGameMessage()
{
    typedef Messages::Private::MemberFunctionMessageHandler<SaveLoadProxy, DeleteSaveGameMessage,
        &SaveLoadProxy::HandleMessage>
        Handler_0x006D1B40;
    Handler_0x006D1B40* h = (Handler_0x006D1B40*)::operator new(0x10);
    if (h != 0) {
        h->Handler_0x006D1B40::MemberFunctionMessageHandler();
        typedef bool (SaveLoadProxy::*Method)(const DeleteSaveGameMessage&);
        Method pm = &SaveLoadProxy::HandleMessage_DeleteSaveGameMessage;
        *reinterpret_cast<Method*>(&h->handlerFn) = pm;

    } else {
        h = 0;
    }
    if ((DeleteSaveGameMessage::GetType::s_guard & 1) == 0) {
        DeleteSaveGameMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        DeleteSaveGameMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)
        ->Register((unsigned int*)SaveLoadProxy::StaticClassInfo(), (unsigned int*)&DeleteSaveGameMessage::s_classInfo,
            (unsigned int)h);
}

// From src/Save/0x006D1BC0_SaveLoadProxy_RegisterHandler_SelectHeroMessage.cpp
// The template header supplies receiver overloads; retain this receiver's layout.

// FUNCTION: 0x006D1BC0
void SaveLoadProxy::RegisterHandler_SelectHeroMessage()
{
    typedef Messages::Private::MemberFunctionMessageHandler<SaveLoadProxy, SelectHeroMessage,
        &SaveLoadProxy::HandleMessage_SelectHeroMessage>
        Handler_0x006D1BC0;
    Handler_0x006D1BC0* h = (Handler_0x006D1BC0*)::operator new(0x10);
    if (h != 0) {
        h->Handler_0x006D1BC0::MemberFunctionMessageHandler();
        struct MemberPointer {
            void* fn;
            int adj;
        } v;
        bool (SaveLoadProxy::*pm)(const SelectHeroMessage&) = &SaveLoadProxy::HandleMessage_SelectHeroMessage;
        v.fn = *(void**)&pm;
        v.adj = 0;
        *reinterpret_cast<MemberPointer*>(&h->handlerFn) = v;
    } else {
        h = 0;
    }
    if ((SelectHeroMessage::GetType::s_guard & 1) == 0) {
        SelectHeroMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        SelectHeroMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)
        ->Register((unsigned int*)SaveLoadProxy::StaticClassInfo(), (unsigned int*)&SelectHeroMessage::s_classInfo,
            (unsigned int)h);
}

// From src/Save/0x006D2000_SaveLoadProxy_RegisterHandler_SetSaveLoadModeMessage.cpp
// The callback catalog supplies overloads, not this receiver's layout.

// FUNCTION: 0x006D2000
void SaveLoadProxy::RegisterHandler_SetSaveLoadModeMessage()
{
    typedef Messages::Private::MemberFunctionMessageHandler<SaveLoadProxy, SetSaveLoadModeMessage,
        &SaveLoadProxy::HandleMessage_SetSaveLoadModeMessage>
        Handler_0x006D2000;
    Handler_0x006D2000* h = (Handler_0x006D2000*)::operator new(0x10);
    if (h != 0) {
        h->Handler_0x006D2000::MemberFunctionMessageHandler();

        struct TargetValue {
            void* fn;
            int adj;
        } v;
        bool (SaveLoadProxy::*pm)(const SetSaveLoadModeMessage&) = &SaveLoadProxy::HandleMessage_SetSaveLoadModeMessage;
        v.fn = *(void**)&pm;
        v.adj = 0;
        *(TargetValue*)&h->handlerFn = v;
    } else {
        h = 0;
    }
    if ((SetSaveLoadModeMessage::GetType::s_guard & 1) == 0) {
        SetSaveLoadModeMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        SetSaveLoadModeMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)
        ->Register((unsigned int*)SaveLoadProxy::StaticClassInfo(), (unsigned int*)&SetSaveLoadModeMessage::s_classInfo,
            (unsigned int)h);
}

// From src/Save/0x006D2100_SaveLoadProxy_RegisterHandler_LoadGameMessage.cpp
// Complete the receiver declaration with its bases and registration members.

// FUNCTION: 0x006D2100
void SaveLoadProxy::RegisterHandler_LoadGameMessage()
{
    typedef Messages::Private::MemberFunctionMessageHandler<SaveLoadProxy, LoadGameMessage,
        &SaveLoadProxy::HandleMessage>
        Handler;
    Handler* h = (Handler*)::operator new(sizeof(Handler));
    if (h) {
        h->Handler::MemberFunctionMessageHandler();
        bool (SaveLoadProxy::*callback)(const LoadGameMessage&) = &SaveLoadProxy::HandleMessage_LoadGameMessage;
        memcpy(&h->handlerFn, &callback, sizeof(callback));
    } else {
        h = 0;
    }
    if ((LoadGameMessage::GetType::s_guard & 1) == 0) {
        LoadGameMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        LoadGameMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)
        ->Register((unsigned int*)StaticClassInfo(), (unsigned int*)&LoadGameMessage::s_classInfo, (unsigned int)h);
}

// From src/Save/0x006CB7A0_SaveLoadProxy_ScreenshotPath.cpp
// FUNCTION: 0x006CB7A0
ECBase::ECString __stdcall SaveLoadProxy::ScreenshotPath(const ECBase::ECString& character, int slot, int kind, bool checkExists)
{
    ECBase::ECString result = SaveGame::SlotFolder(character, slot, kind) + L"\\" + L"screen.dds";
    if (checkExists) {
        ECFileAccess::FileAccess fa(result, DAT_00AF0444, DAT_00AF0458, 2);
        if (fa.handle == INVALID_HANDLE_VALUE) {
            result.Assign(L"");
        }
    }
    return result;
}
