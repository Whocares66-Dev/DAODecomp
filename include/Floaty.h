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
// sizeof 0x50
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
    CCObject *targetObject;           // +0x10
    unsigned int floatyId;            // +0x14
    bool visible;                     // +0x18
    float secondsRemaining;           // +0x1C
    bool pendingRemoval;              // +0x20
    bool stagePositionChanged;        // +0x21
    bool useFixedWorldPosition;       // +0x22
    int lastStackOffset;              // +0x24
    int poolKind;                     // +0x28
    Vector3f fixedWorldPosition;      // +0x30
    Vector3 stagePositionAndDistance; // +0x40
};
