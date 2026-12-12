#pragma once
#include "Math/Vector4f.h"
#include <math.h>
#include <xmmintrin.h>
#include "dao_vc8_intrin.h"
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
    PlayerSteering(CCCreature *c);
    ~PlayerSteering(); // 0x005BDCF0
    void ApplySteering();
    void StopMoving();
    void Reset();
    void LimitTurnRate(Math::Vector4f *direction, float dt);
    void ReadInput(Math::Vector4f *out, unsigned char *unused);
    Math::Vector4f *ReadAnalogAxes(Math::Vector4f *out);
    void StopIfNoInput();
    void UpdateDirection(float dt);
    bool MoveToPoint(Math::Vector4f *position, int unused);
    void Update(float dt);
};
