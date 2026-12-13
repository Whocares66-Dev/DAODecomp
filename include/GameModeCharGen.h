#pragma once
#include "NoWinClassMacros.h"
// GameModeCharGen: a GameMode (sizeof 0x88). Drafted by tools/gen_headers.py
// from the matched files.
#include "GameMode.h"
#include "GameModeController.h"
#include "Game/ScriptConstants.h"
#include <stddef.h>
class CameraRig;
namespace Messages
{
class ClassInfo;
}
class CharGenGoBackMessage;
class ExitToStartMenuMessage;
class FindAbilityChainsMessage;

class GameModeCharGen : public GameMode
{
  public:
    static GameModeCharGen *FromController(GameModeController &controller)
    {
        return static_cast<GameModeCharGen *>(controller.modes[ScriptConst::GM_CHARGEN]);
    }

    DAO_DECLARE_CLASS_INFO(GameMode::StaticClassInfo())
    virtual Messages::ClassInfo *GetClassInfo();          // override slot 0, 0x00719310
    virtual SmartData::SmartObject *Clone();              // override slot 1, 0x007194D0
    virtual void RegisterClass();                         // override slot 2, 0x00719940
    virtual void RegisterMessageHandlers();               // override slot 3, 0x00719910
    virtual ~GameModeCharGen();                           // override slot 4, 0x007193A0
    virtual void Enter();                                 // override slot 6, 0x00719540
    virtual void Leave(int arg);                          // override slot 7, 0x00719690
    virtual void Update(float dt);                        // override slot 8, 0x007193C0
    virtual bool IsFinished();                            // override slot 11, 0x00719250
    virtual bool IsInterruptible();                       // override slot 12, 0x00719260
    virtual bool RunsWorld();                             // override slot 18, 0x005C5E80
    GameModeCharGen(GameModeController *a, CameraRig *b); // 0x00719200
    GameModeCharGen(const GameModeCharGen &other);        // 0x00719340
    static ECBase::ECString s_charGenScreenName;          // 0x00C36490, initialized at 0x00AD1FB0
    // this in ecx: FinishFullScreenGUIForMode sets it (mov ecx,esi at
    // 0x0060B237); the body does not read it
    void RefreshPaperdoll(); // 0x00719490
    void SetFinished();      // 0x00719290

    bool levelUp;   // +0x84
    bool wasPaused; // +0x85
    bool finished;  // +0x86

    // Overloads the handler templates are named by
    // (Messages/Private/MemberFunctionMessageHandler.h); the registrations in the
    // sources use the library-named HandleMessage_<Message> members.
  public:
    bool HandleMessage(const ::CharGenGoBackMessage &message);
    bool HandleMessage(const ::ExitToStartMenuMessage &message);
    bool HandleMessage(const ::FindAbilityChainsMessage &message);
};
