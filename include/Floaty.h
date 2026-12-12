#pragma once
#include <windows.h>
#include <xmmintrin.h>
#include <string>
#include "Math/Vector3.h"
#include "Math/Vector4f.h"
#include "Math/Vector3f.h"
class CCObject;
class CCCreature;
namespace ECBase
{
class ECString;
}
class Floaty
{
  public:
    Floaty();
    virtual ~Floaty() throw();
    virtual void Init(bool announce, CCObject *obj, unsigned int id);
    virtual bool IsKind(int kind) = 0;
    virtual bool HasStyle(int style);
    virtual void Update(float dt);
    virtual void SetMessage(const ECBase::ECString *text, int style, unsigned int colour, float duration);
    virtual void SetIcon(const ECBase::ECString *name);
    virtual void OnSignalDamage(CCCreature *creature);
    void QueueCreate(int symbolId);
    void QueueDestroy();
    void Show();
    void Hide();
    CCObject *targetObject;
    unsigned int floatyId;
    bool visible;
    float secondsRemaining;
    bool pendingRemoval, stagePositionChanged, useFixedWorldPosition;
    int lastStackOffset, poolKind, unk2C;
    Vector3f fixedWorldPosition; // +0x30
    Vector3 stagePositionAndDistance;
};
