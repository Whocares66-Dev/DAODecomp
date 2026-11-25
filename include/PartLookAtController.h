#pragma once
// Drafted by tools/gen_headers.py for PartLookAtController: verify and fix; every line is from what matched files prove.
// sizeof 0x44 (structs.csv / matched files), 1 virtual slots own, 0 overrides.
#include "Quaternion.h"
#include <stddef.h>
class AnimBase;
namespace LookAt { class PartConfig; }

class PartLookAtController {
public:
    virtual ~PartLookAtController();  // new slot 0, 0x0069FCA0
    float NormalizedToClipTime(float u);  // 0x007F53C0
    PartLookAtController(void* s, void* owner);  // 0x007F5BC0
    void StartClips();  // 0x007F5A20
    void Update(float dt, float qx, float qy, float qz, float qw, bool forceApply);  // 0x007F53E0

    LookAt::PartConfig* settings;  // +0x4 structs.csv
    float minSpeed;  // +0x8
    float maxSpeed;  // +0xC
    float speed;  // +0x10
    float speed_14;  // +0x14
    AnimBase* host;  // +0x18
    bool hasClips;  // +0x1C
    char pad_001D[0x3];  // +0x1D nothing proves a field here
    float sweepLength;  // +0x20
    Quaternion rotation;  // +0x24
    float lastCentre;  // +0x34
    float lastUp;  // +0x38
    float lastDown;  // +0x3C
    float lastTime;  // +0x40
};
typedef char PartLookAtController_off_settings[offsetof(PartLookAtController, settings) == 0x4 ? 1 : -1];
typedef char PartLookAtController_off_minSpeed[offsetof(PartLookAtController, minSpeed) == 0x8 ? 1 : -1];
typedef char PartLookAtController_off_maxSpeed[offsetof(PartLookAtController, maxSpeed) == 0xC ? 1 : -1];
typedef char PartLookAtController_off_speed[offsetof(PartLookAtController, speed) == 0x10 ? 1 : -1];
typedef char PartLookAtController_off_speed_14[offsetof(PartLookAtController, speed_14) == 0x14 ? 1 : -1];
typedef char PartLookAtController_off_host[offsetof(PartLookAtController, host) == 0x18 ? 1 : -1];
typedef char PartLookAtController_off_hasClips[offsetof(PartLookAtController, hasClips) == 0x1C ? 1 : -1];
typedef char PartLookAtController_off_sweepLength[offsetof(PartLookAtController, sweepLength) == 0x20 ? 1 : -1];
typedef char PartLookAtController_off_rotation[offsetof(PartLookAtController, rotation) == 0x24 ? 1 : -1];
typedef char PartLookAtController_off_lastCentre[offsetof(PartLookAtController, lastCentre) == 0x34 ? 1 : -1];
typedef char PartLookAtController_off_lastUp[offsetof(PartLookAtController, lastUp) == 0x38 ? 1 : -1];
typedef char PartLookAtController_off_lastDown[offsetof(PartLookAtController, lastDown) == 0x3C ? 1 : -1];
typedef char PartLookAtController_off_lastTime[offsetof(PartLookAtController, lastTime) == 0x40 ? 1 : -1];
typedef char PartLookAtController_size[sizeof(PartLookAtController) == 0x44 ? 1 : -1];
