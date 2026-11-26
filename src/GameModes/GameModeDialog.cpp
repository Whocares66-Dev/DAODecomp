#include "CutscenePlayer.h"
#include "GameModeDialog.h"
#include "Conversation.h"
#include "SmartData/Attribute.h"
#include "CCObject.h"
#include "MessageRegistry.h" // verified class header (tools/adopt.py)
#include <vector>
#include "MessageRegistry.h"
#include "SelectResponseMessage.h"
#include "Messages/Message.h"
#include "Messages/GameMessage.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "SkipDialogMessage.h"
#include "LocString.h"

typedef LocString (Conversation::*GetLineLocStringVal)(unsigned int);

void* __cdecl GetControlledCreature();
void* __fastcall GetHeroCreature(void* self);

inline Messages::Private::MessageHandler::MessageHandler() { }
typedef Messages::Private::MemberFunctionMessageHandler<GameModeDialog, SelectResponseMessage,
    &GameModeDialog::HandleMessage>
    Handler;
template <> inline Handler::MemberFunctionMessageHandler()
{
    typedef bool (GameModeDialog::*Callback)(const SelectResponseMessage&);
    *reinterpret_cast<Callback*>(&handlerFn)
        = reinterpret_cast<Callback>(&GameModeDialog::HandleMessage_SelectResponseMessage);
}

namespace ECMemory
{
void __cdecl Free(void* p);
}

struct AcceptRecord {
    int unk0;
    bool forced;
    char pad[3];
    Conversation* conv;
};

class AcceptDataSource
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual AcceptRecord* Query();
};

class MoviePlayer
{
public:
    virtual void vf0();
    virtual void vf4();
    virtual void vf8();
    virtual void vfC();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual unsigned char IsPlaying();
};

class GraphicsDriver
{
public:
    virtual void vf0();
    virtual void vf4();
    virtual void vf8();
    virtual void vfC();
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
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void vf9C();
    virtual void vfA0();
    virtual void vfA4();
    virtual void vfA8();
    virtual void vfAC();
    virtual void vfB0();
    virtual void vfB4();
    virtual void vfB8();
    virtual void vfBC();
    virtual MoviePlayer* GetMoviePlayer();
};

extern GraphicsDriver* g_graphics;

// From src/GameModes/0x0068CC30_GameModeDialog_IsParticipant.cpp

// FUNCTION: 0x0068CC30
bool GameModeDialog::IsParticipant(unsigned int creatureId)
{
    if (!leaving) {
        if (conversation != 0) {
            return conversation->HasParticipant(creatureId);
        }
        if (lineCutscene != 0) {
            return lineCutscene->IsObjectBound(creatureId);
        }
    }
    return false;
}

// From src/GameModes/0x0068D270_GameModeDialog_GetCameraPartner.cpp
// FUNCTION: 0x0068D270
void* GameModeDialog::GetCameraPartner()
{
    void* creature = GetControlledCreature();
    bool useHero = true;
    if (creature != 0) {
        SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage,
            SmartData::ObserverNotification>* attr
            = reinterpret_cast<SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                SmartData::ObserverNotification>*>((char*)creature + 4);
        if (attr->Get() != ownerId) {
            useHero = false;
        }
    }
    if (useHero) {
        return GetHeroCreature(this);
    }
    return creature;
}

// From src/GameModes/0x0068D810_GameModeDialog_MarkFinished.cpp
// FUNCTION: 0x0068D810
void GameModeDialog::MarkFinished()
{
    CCObject* cam = (CCObject*)GetCameraPartner();
    if (cam != 0) {
        cam->SetFade(1.0f, false);
    }
    finished = true;
}

// From src/GameModes/0x0068F0C0_GameModeDialog_GetClassInfo.cpp
// FUNCTION: 0x0068F0C0
Messages::ClassInfo* GameModeDialog::GetClassInfo()
{
    return StaticClassInfo();
}

// From src/GameModes/0x0068F280_GameModeDialog_RegisterMessageHandlers.cpp
// FUNCTION: 0x0068F280
void GameModeDialog::RegisterMessageHandlers()
{
    GameModeDialog* self = (GameModeDialog*)MessageRegistry::Get();
    self->RegisterHandler_SelectResponseMessage();
    self = (GameModeDialog*)MessageRegistry::Get();
    self->RegisterHandler_SkipDialogMessage();
}

// From src/GameModes/0x0068F820_GameModeDialog_AddKeptCreature.cpp
// FUNCTION: 0x0068F820
void GameModeDialog::AddKeptCreature(unsigned int creatureId)
{
    keptCreatures.push_back(creatureId);
}

// From src/GameModes/0x0068F0F0_GameModeDialog_RegisterHandler_SelectResponseMessage.cpp
// FUNCTION: 0x0068F0F0
void GameModeDialog::RegisterHandler_SelectResponseMessage()
{
    Handler* h = new Handler();
    if ((SelectResponseMessage::GetType::s_guard & 1) == 0) {
        SelectResponseMessage::GetType::s_guard = SelectResponseMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        SelectResponseMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)
        ->Register(
            (unsigned int*)StaticClassInfo(), (unsigned int*)&SelectResponseMessage::s_classInfo, (unsigned int)h);
}

// From src/GameModes/0x0068FDA0_GameModeDialog_AcceptData.cpp
// FUNCTION: 0x0068FDA0
bool GameModeDialog::AcceptData(void* data)
{
    AcceptDataSource* src = (AcceptDataSource*)data;
    AcceptRecord* r = src->Query();
    if (r == 0) {
        src->Slot0();
        return false;
    }
    Conversation* c = r->conv;
    pendingConversation = c;
    if (c != 0) {
        forced = r->forced;
        if (!c->Start() && !forced) {
            pendingConversation->PlayStartLine();
            ResetConversationState();
            CutscenePlayer* p = lineCutscene;
            if (p != 0) {
                p->~CutscenePlayer();
                ECMemory::Free(p);
                lineCutscene = 0;
            }
            pendingConversation = 0;
            finished = true;
            return false;
        }
        return true;
    }
    return false;
}

// From src/GameModes/0x00692200_GameModeDialog_ShouldUpdateLod.cpp
// FUNCTION: 0x00692200
bool GameModeDialog::ShouldUpdateLod()
{
    MoviePlayer* player = g_graphics->GetMoviePlayer();
    return !player->IsPlaying();
}

// From src/GameModes/0x0068F1F0_GameModeDialog_RegisterHandler_SkipDialogMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GameModeDialog, SkipDialogMessage,
    &GameModeDialog::HandleMessage>
    Handler_0x0068F1F0;
template <> inline Handler_0x0068F1F0::MemberFunctionMessageHandler()
{
    typedef bool (GameModeDialog::*Callback)(const SkipDialogMessage&);
    *reinterpret_cast<Callback*>(&handlerFn)
        = reinterpret_cast<Callback>(&GameModeDialog::HandleMessage_SkipDialogMessage);
}

// FUNCTION: 0x0068F1F0
void GameModeDialog::RegisterHandler_SkipDialogMessage()
{
    Handler_0x0068F1F0* h = new Handler_0x0068F1F0();
    if ((SkipDialogMessage::GetType::s_guard & 1) == 0) {
        SkipDialogMessage::GetType::s_guard = SkipDialogMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        SkipDialogMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)
        ->Register((unsigned int*)StaticClassInfo(), (unsigned int*)&SkipDialogMessage::s_classInfo, (unsigned int)h);
}

// From src/GameModes/0x0068DC10_GameModeDialog_HandleMessage_SkipDialogMessage.cpp
// FUNCTION: 0x0068DC10
bool GameModeDialog::HandleMessage_SkipDialogMessage(const ::SkipDialogMessage& message)
{
    if (finished || !(inputLockout <= 0.0f)) return false;
    skipped = true;
    if (!lineSkippedOnce) {
        Conversation* conv = conversation;
        lineSkippedOnce = true;
        if (conv && (unsigned int)shownLine < (unsigned int)conv->GetLineCount()) ++skippedCount;
    }
    if (lineCutscene && lineCutscene->state == 3) {
        if (lineCutscene->SeekToNextSkipMarker()) return true;
        lineCutscene->skipped = true;
    }
    if (lineTimer >= 0.0f) {
        int line = npcLine;
        Conversation* conv = conversation;
        lineTimer = -1.0f;
        conv->OfferReplies(line);
    }
    ECBase::ECDynArray<int>* replies = reinterpret_cast<ECBase::ECDynArray<int>*>(&offeredReplies);
    bool take = replies->size() &&
        (*(int*)replies->At(0) == -1 ||
         ((int*)(conversation->*reinterpret_cast<GetLineLocStringVal>(&Conversation::GetLineLocString))(*(int*)replies->At(0)).GetText())[5] == 0);
    if (take) return TakeReply(0);
    skipped = false;
    return false;
}
