#pragma once
#include "NoWinClassMacros.h"
// GameModePregame: a GameMode (sizeof 0xC8). Drafted by tools/gen_headers.py
// from the matched files.
#include "SmartData/Attribute.h"
#include "SmartData/IndexedMemberLookup.h"
#include "SmartData/InternalStorage.h"
#include "SmartData/NoMemberLookup.h"
#include "SmartData/ObserverNotification.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "GameMode.h"
#include <string>
#include <vector>
#include <stddef.h>
class GameModeController;
class PopupData;
class RefreshCreditEntriesMessage;
class ShowCreditsData;
class ShowCreditsMessage;

class GameModePregame : public GameMode
{
  public:
    DAO_DECLARE_CLASS_INFO(GameMode::StaticClassInfo())
    virtual Messages::ClassInfo *GetClassInfo();   // override slot 0, 0x0064D370
    virtual SmartData::SmartObject *Clone();       // override slot 1, 0x0064D730
    virtual int RegisterClass();                   // override slot 2, 0x0064DB50
    virtual void RegisterMessageHandlers();        // override slot 3, 0x0064DB30
    virtual ~GameModePregame();                    // override slot 4, 0x0064D430
    virtual bool AcceptData(void *data);           // override slot 5, 0x0064CA30
    virtual void Enter();                          // override slot 6, 0x0064CB50
    virtual void Leave(int arg);                   // override slot 7, 0x0064CF30
    virtual void Update(float dt);                 // override slot 8, 0x0064CD20
    virtual bool TakesData();                      // override slot 9, 0x004137C0
    virtual bool IsInterruptible();                // override slot 12, 0x004137C0
    GameModePregame(const GameModePregame &other); // 0x0064D450
    GameModePregame(GameModeController *controller,
                    CameraRig *camera);                                                         // 0x0064D520
    bool HandleMessage_RefreshCreditEntriesMessage(const RefreshCreditEntriesMessage &message); // 0x0064D7A0
    bool HandleMessage_ShowCreditsMessage(ShowCreditsData *message);                            // 0x0064D050
    void RegisterHandler_RefreshCreditEntriesMessage();                                         // 0x0064DAA0
    void RegisterHandler_ShowCreditsMessage();                                                  // 0x0064D0F0
    static ECBase::ECString __cdecl MakeCreditsFileName(const ECBase::ECString &name);          // 0x0064CD70

    int initialSceneId; // +0x84
    PopupData *popup;   // +0x88
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        member8C; // +0x8C
    SmartData::Attribute<
        ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                                SmartData::ObserverNotification> >,
        SmartData::IndexedMemberLookup, SmartData::InternalStorage,
        SmartData::ObserverNotification>
        member9C;                                  // +0x9C
    ECBase::ECDynArray<ECBase::ECString> memberB8; // +0xB8

    // Overloads the handler templates are named by
    // (Messages/Private/MemberFunctionMessageHandler.h); the registrations in the
    // sources use the library-named HandleMessage_<Message> members.
  public:
    bool HandleMessage(const ::RefreshCreditEntriesMessage &message);
    bool HandleMessage(const ::ShowCreditsMessage &message);
};
typedef char GameModePregame_off_initialSceneId[offsetof(GameModePregame, initialSceneId) == 0x84 ? 1 : -1];
typedef char GameModePregame_off_popup[offsetof(GameModePregame, popup) == 0x88 ? 1 : -1];
typedef char GameModePregame_off_member8C[offsetof(GameModePregame, member8C) == 0x8C ? 1 : -1];
typedef char GameModePregame_off_member9C[offsetof(GameModePregame, member9C) == 0x9C ? 1 : -1];
typedef char GameModePregame_off_memberB8[offsetof(GameModePregame, memberB8) == 0xB8 ? 1 : -1];
typedef char GameModePregame_size_check[sizeof(GameModePregame) == 0xC8 ? 1 : -1];
