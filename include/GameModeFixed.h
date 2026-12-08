#pragma once
// Drafted by tools/gen_headers.py for GameModeFixed: verify and fix; every line
// is from what matched files prove. sizeof 0x84 (structs.csv / matched files),
// 0 virtual slots own, 6 overrides.
#include "GameMode.h"
#include <stddef.h>
class CameraRig;
class Quaternion;

class GameModeFixed : public GameMode
{
  public:
    virtual ~GameModeFixed();    // override slot 4, 0x0076D330
    virtual void Enter();        // override slot 6, 0x0076D1F0
    virtual void Leave(int arg); // override slot 7, 0x0076D270
    virtual bool IsBaseMode();   // override slot 10, 0x004137C0
    virtual bool RunsWorld()     // override slot 18, Stub::ReturnFalse 0x005C5E80
    {
        return false;
    }
    virtual void GetCameraPose(Math::Vector4f *outPosition,
                               Quaternion *outOrientation); // override slot 23, 0x0076D350
    // virtual ~GameModeFixed();  // override slot 2 of the table at +8,
    // 0x0076D320 (not declared: secondary table) virtual ~GameModeFixed();  //
    // override slot 1 of the table at +28, 0x0076D300 (not declared: secondary
    // table) virtual ~GameModeFixed();  // override slot 0 of the table at +32,
    // 0x0076D310 (not declared: secondary table)
    GameModeFixed(int a, CameraRig * b); // 0x0076D190
};
typedef char GameModeFixed_size[sizeof(GameModeFixed) == 0x84 ? 1 : -1];
