#pragma once
#include "NoWinClassMacros.h"
// sizeof 0x700; 0 virtual slots of its own, 10 overrides.
#include "GameModeExplore.h"
#include <stddef.h>
class CameraRig;

class GameModeCombat : public GameModeExplore
{
  public:
    DAO_DECLARE_CLASS_INFO(GameModeExplore::StaticClassInfo())
    virtual Messages::ClassInfo *GetClassInfo(); // override slot 0, 0x0076E7F0 (same type as GameModeExplore
                                                 // slot 0)
    virtual SmartData::SmartObject *Clone();     // override slot 1, 0x0076E8A0
    virtual void RegisterClass();                // override slot 2, 0x0076E830 (same type as
                                                 // GameModeExplore slot 2)
    virtual void RegisterMessageHandlers();      // override slot 3, 0x005BDCF0
    virtual ~GameModeCombat();                   // override slot 4, 0x0076E880
    virtual void Enter();                        // override slot 6, 0x0076E5B0
    virtual void Leave(int arg);                 // override slot 7, 0x0076E630
    virtual void Update(float dt);               // override slot 8, 0x0076E6C0
    virtual bool ShouldShowSelectionRings();     // override slot 16, 0x004137C0
    virtual void UpdateLookAtOffset();           // override slot 30, 0x005BDCF0
    // virtual ~GameModeCombat();  // override slot 2 of the table at +8,
    // 0x0076E7E0 (not declared: secondary table) virtual ~GameModeCombat();  //
    // override slot 1 of the table at +28, 0x0076E7C0 (not declared: secondary
    // table) virtual ~GameModeCombat();  // override slot 0 of the table at +32,
    // 0x0076E7D0 (not declared: secondary table)
    GameModeCombat(GameModeController *a, CameraRig *b); // 0x0076E920
};
