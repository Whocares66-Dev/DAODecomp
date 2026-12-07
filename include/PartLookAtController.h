#pragma once
// Drafted by tools/gen_headers.py for PartLookAtController: verify and fix;
// every line is from what matched files prove. sizeof 0x44 (structs.csv /
// matched files), 1 virtual slots own, 0 overrides.
#include "Quaternion.h"
#include <stddef.h>
namespace LookAt { class PartConfig; }
class AnimBase;

class PartLookAtController
{
  public:
    virtual ~PartLookAtController()
    {
    } // new slot 0, 0x0069FCA0
    float NormalizedToClipTime(float u);                  // 0x007F53C0
    PartLookAtController(LookAt::PartConfig *s, AnimBase *owner);           // 0x007F5BC0
    void StartClips();                                    // 0x007F5A20
    void Update(float dt, Quaternion q, bool forceApply); // 0x007F53E0

    // +0x4: the part's LookAt::PartConfig (0x34 bytes, one of
    // LookAt::s_partConfigs; 0x007F5BD3 mov [esi+4],eax in the constructor).
    // Typed void* because LookAt (include/LookAt.h) holds three of these by value
    // and so must be complete first, while its nested LookAt::PartConfig cannot
    // be named before LookAt is defined; readers cast to LookAt::PartConfig*.
    LookAt::PartConfig *settings;
    float speedMultiplier; // +0x8 LookAt::SetTurnSpeedMultiplier 0x006C9F17 (fst
                           // [ecx+0x18], part+0x8); the constructor stores 1.0
                           // (0x007F5C03)
    float minSpeed;        // +0xC 0x007F5C18 fstp [esi+0xc] from config+0x24 in the
                           // constructor
    float maxSpeed;        // +0x10 0x007F5C1E fstp [esi+0x10] from config+0x28
    float speed;           // +0x14 Update 0x007F5629; the constructor,
                           // SetTurnSpeedMultiplier and LookAt::Enable store -1.0
    AnimBase *host;        // +0x18
    bool hasClips;         // +0x1C
    char pad_001D[0x3];    // +0x1D nothing proves a field here
    float sweepLength;     // +0x20
    Quaternion rotation;   // +0x24
    float lastCentre;      // +0x34
    float lastUp;          // +0x38
    float lastDown;        // +0x3C
    float lastTime;        // +0x40
};
typedef char PartLookAtController_off_settings[offsetof(PartLookAtController, settings) == 0x4 ? 1 : -1];
typedef char PartLookAtController_off_speedMultiplier[offsetof(PartLookAtController, speedMultiplier) == 0x8 ? 1 : -1];
typedef char PartLookAtController_off_minSpeed[offsetof(PartLookAtController, minSpeed) == 0xC ? 1 : -1];
typedef char PartLookAtController_off_maxSpeed[offsetof(PartLookAtController, maxSpeed) == 0x10 ? 1 : -1];
typedef char PartLookAtController_off_speed[offsetof(PartLookAtController, speed) == 0x14 ? 1 : -1];
typedef char PartLookAtController_off_host[offsetof(PartLookAtController, host) == 0x18 ? 1 : -1];
typedef char PartLookAtController_off_hasClips[offsetof(PartLookAtController, hasClips) == 0x1C ? 1 : -1];
typedef char PartLookAtController_off_sweepLength[offsetof(PartLookAtController, sweepLength) == 0x20 ? 1 : -1];
typedef char PartLookAtController_off_rotation[offsetof(PartLookAtController, rotation) == 0x24 ? 1 : -1];
typedef char PartLookAtController_off_lastCentre[offsetof(PartLookAtController, lastCentre) == 0x34 ? 1 : -1];
typedef char PartLookAtController_off_lastUp[offsetof(PartLookAtController, lastUp) == 0x38 ? 1 : -1];
typedef char PartLookAtController_off_lastDown[offsetof(PartLookAtController, lastDown) == 0x3C ? 1 : -1];
typedef char PartLookAtController_off_lastTime[offsetof(PartLookAtController, lastTime) == 0x40 ? 1 : -1];
typedef char PartLookAtController_size[sizeof(PartLookAtController) == 0x44 ? 1 : -1];
