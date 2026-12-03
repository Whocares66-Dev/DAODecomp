#pragma once
#include "NoWinClassMacros.h"
// GameModeMovie: a GameMode (sizeof 0x9C). Drafted by tools/gen_headers.py from
// the matched files.
#include "GameMode.h"
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include <stddef.h>
namespace Messages
{
class ClassInfo;
}
class SkipMovieMessage;
class GameModeController;

class GameModeMovie : public GameMode
{
  public:
    DAO_DECLARE_CLASS_INFO(GameMode::StaticClassInfo())
    virtual Messages::ClassInfo *GetClassInfo(); // override slot 0, 0x006DC3E0
    virtual SmartData::SmartObject *Clone();     // override slot 1, 0x006DC530
    virtual void RegisterClass();                // override slot 2, 0x006DC410
    virtual void RegisterMessageHandlers();      // override slot 3, 0x006DC1F0
    virtual ~GameModeMovie();                    // override slot 4, 0x006DC460
    virtual void Enter();                        // override slot 6, 0x006DBDA0
    virtual void Leave(int arg);                 // override slot 7, 0x006DBE20
    virtual void Update(float dt);               // override slot 8, 0x006DC200
    virtual bool IsFinished();                   // override slot 11, 0x006DC3A0
    virtual bool RunsWorld();                    // override slot 18, 0x005C5E80
    virtual void UpdateCursorShape(float dt);    // override slot 28, 0x0068CD50
    void Finish();                               // 0x006DC040
    GameModeMovie(const GameModeMovie &other);   // 0x006DC480
    GameModeMovie(GameModeController *controller,
                  CameraRig *camera);                                       // 0x006DC5A0
    bool HandleMessage_SkipMovieMessage(const ::SkipMovieMessage &message); // 0x006DC130
    void PlayMovie(ECBase::ECString *name);                                 // 0x006DC680
    unsigned char PlayStartupMovies();                                      // 0x006DC730
    void QueueMovie(ECBase::ECString *name);                                // 0x006DC660
    void RegisterHandler_SkipMovieMessage();                                // 0x006DC160
    bool StartMovie(ECBase::ECString *name);                                // 0x006DBEF0

    bool playing;                                    // +0x84
    char pad_0085[0x3];                              // +0x85 nothing proves a field here
    ECBase::ECDynArray<ECBase::ECString> movieQueue; // +0x88
    bool returnToStartMenu;                          // +0x98
    bool disabled;                                   // +0x99

    // Overloads the handler templates are named by
    // (Messages/Private/MemberFunctionMessageHandler.h); the registrations in the
    // sources use the library-named HandleMessage_<Message> members.
  public:
    bool HandleMessage(const ::SkipMovieMessage &message);
};
typedef char GameModeMovie_off_playing[offsetof(GameModeMovie, playing) == 0x84 ? 1 : -1];
typedef char GameModeMovie_off_movieQueue[offsetof(GameModeMovie, movieQueue) == 0x88 ? 1 : -1];
typedef char GameModeMovie_off_returnToStartMenu[offsetof(GameModeMovie, returnToStartMenu) == 0x98 ? 1 : -1];
typedef char GameModeMovie_off_disabled[offsetof(GameModeMovie, disabled) == 0x99 ? 1 : -1];
typedef char GameModeMovie_size_check[sizeof(GameModeMovie) == 0x9C ? 1 : -1];
