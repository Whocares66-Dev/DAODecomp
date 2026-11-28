#pragma once
#include "Math/Vector4f.h"
#include <math.h>
#include <xmmintrin.h>
#include "dao_vc8_intrin.h"
#pragma intrinsic(_ReadWriteBarrier)
#include "EffectsHolder.h"
class CCCreature;
class PlayerSteering
{
  public:
    CCCreature *creature;
    int pad4[3];
    Math::Vector4f direction;
    float magnitude;
    unsigned char reverse, changed, pad26[2];
    float unk28;
    int pad2C;
    float cameraYaw, heading, facing;
    unsigned char unk3C, unk3D, cameraTurning, pad3F;
    Math::Vector4f lastMovePoint;
    unsigned int lastMoveTick;
    PlayerSteering(void *c);
    ~PlayerSteering(); // 0x005BDCF0
    void ApplySteering();
    void StopMoving();
    void Reset();
    void LimitTurnRate(float *direction, float dt);
    void ReadInput(float *out, int unused);
    void ReadInput(float *out, unsigned char *unused);
    float *ReadAnalogAxes(float *out);
    void StopIfNoInput();
    void UpdateDirection(float dt);
    bool MoveToPoint(Math::Vector4f *position, int unused);
    void Update(float dt);
};
