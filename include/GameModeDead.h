#pragma once
#include "NoWinClassMacros.h"
// GameModeDead: a GameMode (sizeof 0x84). Drafted by tools/gen_headers.py from
// the matched files.
#include "GameMode.h"
#include <stddef.h>
namespace Messages
{
class ClassInfo;
}
class DeathResurrectPartyMessage;

class GameModeDead : public GameMode
{
  public:
    DAO_DECLARE_CLASS_INFO(GameMode::StaticClassInfo())
    virtual int vf78(int arg);                   // new slot 30, 0x00917480 (Stub::ReturnOne_4)
    virtual int vf7C();                          // new slot 31, 0x0079B310
    virtual Messages::ClassInfo *GetClassInfo(); // override slot 0, 0x0076E050
    virtual SmartData::SmartObject *Clone();     // override slot 1, 0x0076E380
    virtual void RegisterClass();                // override slot 2, 0x0076E560
    virtual void RegisterMessageHandlers();      // override slot 3, 0x0076E550
    virtual ~GameModeDead();                     // override slot 4, 0x0076E080
    virtual void Enter();                        // override slot 6, 0x0076E0F0
    virtual void Leave(int arg);                 // override slot 7, 0x0076E2D0
    virtual void Update(float dt);               // override slot 8, 0x0076E000
    virtual bool IsBaseMode();                   // override slot 10, 0x004137C0
    GameModeDead(int a, int b);                  // 0x0076E0A0
    bool HandleMessage_DeathResurrectPartyMessage(const ::DeathResurrectPartyMessage &message); // 0x0076E400
    void RegisterHandler_DeathResurrectPartyMessage();                                          // 0x0076E4C0

    // Overloads the handler templates are named by
    // (Messages/Private/MemberFunctionMessageHandler.h); the registrations in the
    // sources use the library-named HandleMessage_<Message> members.
  public:
    bool HandleMessage(const ::DeathResurrectPartyMessage &message);
};
typedef char GameModeDead_size_check[sizeof(GameModeDead) == 0x84 ? 1 : -1];
