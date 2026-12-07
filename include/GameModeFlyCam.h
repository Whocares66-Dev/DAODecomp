#pragma once
#include "NoWinClassMacros.h"
// Drafted by tools/gen_headers.py for GameModeFlyCam: verify and fix; every
// line is from what matched files prove. sizeof 0x84 (structs.csv / matched
// files), 0 virtual slots own, 9 overrides.
#include "GameMode.h"
#include "Messages/ClassInfo.h"
#include <stddef.h>
#ifdef GetClassInfo
#undef GetClassInfo // windows.h macros: they would rename the
                    // GetClassInfo/RegisterClass overrides (to ...A) and add
                    // two slots
#endif
#ifdef RegisterClass
#undef RegisterClass
#endif
class CameraRig;
namespace Messages
{
class ClassInfo;
}

class GameModeFlyCam : public GameMode
{
  public:
    DAO_DECLARE_CLASS_INFO(GameMode::StaticClassInfo())
    virtual Messages::ClassInfo *GetClassInfo(); // override slot 0, 0x0076D450
    virtual SmartData::SmartObject *Clone();     // override slot 1, 0x0076DD20
    virtual void RegisterClass();                // override slot 2, 0x0076DDA0
    virtual void RegisterMessageHandlers();      // override slot 3, 0x005BDCF0
    virtual ~GameModeFlyCam();                   // override slot 4, 0x0076D480
    virtual void Enter();                        // override slot 6, 0x0076D4A0
    virtual void Leave(int arg);                 // override slot 7, 0x0076D560
    virtual void Update(float dt);               // override slot 8, 0x0076DDF0
    virtual bool IsBaseMode();                   // override slot 10, 0x004137C0
    // virtual ~GameModeFlyCam();  // override slot 2 of the table at +8,
    // 0x0076D440 (not declared: secondary table) virtual ~GameModeFlyCam();  //
    // override slot 1 of the table at +28, 0x0076D420 (not declared: secondary
    // table) virtual ~GameModeFlyCam();  // override slot 0 of the table at +32,
    // 0x0076D430 (not declared: secondary table)
    GameModeFlyCam(int a, CameraRig *b);       // 0x0076D3C0
    bool UpdateAnalogInput(float dt);     // 0x0076D950
    int UpdateMouseLook();                // 0x0076D620
    static const float s_slowSpeedFactor; // 0x00B1D698
    static const float s_fastSpeedFactor; // 0x00B1D69C
};
typedef char GameModeFlyCam_size[sizeof(GameModeFlyCam) == 0x84 ? 1 : -1];
