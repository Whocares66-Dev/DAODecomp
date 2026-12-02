#pragma once
#include "NoWinClassMacros.h"
#include <stddef.h>
#include "SmartData/SmartObject.h"
#include "SmartData/Attribute.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"

class GameModeDialog;
class Response;
class SelectResponseMessage;

// Embedded in GameModeDialog at +0x84 (sizeof 0xE8, inherits
// SmartData::SmartObject at +0x0). Offsets verified from
// ConversationData::ConversationData 0x0068FF10, SetTextAndHasVO 0x0068CBD0,
// ClearResponses 0x00690700, and GameModeDialog_off_picture (0x84 + 0x80 ==
// 0x104) / speakerId (0x84 + 0xE8 == 0x16C).
class ConversationData : public SmartData::SmartObject
{
  public:
    DAO_DECLARE_CLASS_INFO_OUT_OF_LINE() // StaticClassInfo 0x006902A0
    // 0x006902A0 again, under the address library's name for it (declared only;
    // the whole-program link binds it to StaticClassInfo's address).
    static Messages::ClassInfo *StaticMessageReceiverType();

    ConversationData(GameModeDialog *ownerDialog);   // 0x0068FF10
    ConversationData(const ConversationData &other); // 0x006903F0

    virtual Messages::ClassInfo *GetClassInfo(); // override slot 0, 0x00690300
    virtual SmartData::SmartObject *Clone();     // override slot 1, 0x006907A0
    virtual int RegisterClass();                 // override slot 2, 0x006903A0
    virtual void RegisterMessageHandlers();      // override slot 3, 0x00690390
    // No user-declared destructor: the original's is implicit. Its body at
    // 0x0068EE70 stores none of ConversationData's vftables
    // (0x00B0E5A8/0x00B0E598/0x00B0E53C/0x00B0E524, stored only by the
    // constructors 0x0068FF10, 0x006903F0); a user-declared one, even empty,
    // re-stores them. (implicit) virtual ~ConversationData(); // override slot 4,
    // 0x0068EE70

    void SetTextAndHasVO(const ECBase::ECString &text, bool hasVO);                 // 0x0068CBD0
    void AddResponse(const ECBase::ECString &text, int icon);                       // 0x00690670
    void ClearResponses();                                                          // 0x00690700
    void RegisterHandler_SelectResponseMessage();                                   // 0x00690310
    bool HandleMessage_SelectResponseMessage(const SelectResponseMessage &message); // 0x0068D260

    // Overload the handler template is named by
    // (Messages/Private/MemberFunctionMessageHandler.h).
    bool HandleMessage(const SelectResponseMessage &message);

    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        npcLine; // +0x58
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        picture; // +0x80
    SmartData::Attribute<ECBase::ECDynArray<Response *>, SmartData::IndexedPointerMemberLookup,
                         SmartData::InternalStorage, SmartData::ObserverNotification>
        responses; // +0xA8
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        responsesReady; // +0xC4
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        hasVO;             // +0xD4
    GameModeDialog *owner; // +0xE4
};

typedef char ConversationData_off_npcLine[offsetof(ConversationData, npcLine) == 0x58 ? 1 : -1];
typedef char ConversationData_off_picture[offsetof(ConversationData, picture) == 0x80 ? 1 : -1];
typedef char ConversationData_off_responses[offsetof(ConversationData, responses) == 0xA8 ? 1 : -1];
typedef char ConversationData_off_responsesReady[offsetof(ConversationData, responsesReady) == 0xC4 ? 1 : -1];
typedef char ConversationData_off_hasVO[offsetof(ConversationData, hasVO) == 0xD4 ? 1 : -1];
typedef char ConversationData_off_owner[offsetof(ConversationData, owner) == 0xE4 ? 1 : -1];
typedef char ConversationData_size[sizeof(ConversationData) == 0xE8 ? 1 : -1];
