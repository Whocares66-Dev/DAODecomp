#pragma once
// CCSoundObjectPannable : CCSoundObject, the sound that follows an owner (RTTI
// typeinfo 0x00C109F0, vftable 0x00B223E4). Fields from its constructor
// 0x007C2B20 (the highest store is +0x4D0).
#include "CCSoundObject.h"
#include "Math/Vector3f.h"

class CCTriggerAudioVolume;

class CCSoundObjectPannable : public CCSoundObject
{
  public:
    CCSoundObjectPannable(CCTriggerAudioVolume *owner, int objectId); // 0x007C2B20
    virtual ~CCSoundObjectPannable()
    {
    }
    virtual void AIUpdate(float seconds);                   // slot 88, 0x007C2EE0
    virtual CCSoundObjectPannable *AsSoundObjectPannable(); // CGameObject slot 17, folded Stub::ReturnThis 0x0079AF30
    virtual int CreateEventInstance();                      // slot 112, 0x007C2750

    float unk4B0;                      // +0x4B0
    float unk4B4;                      // +0x4B4
    CCTriggerAudioVolume *ownerVolume; // +0x4B8
    int pad4BC;
    Vector3f lastListenerPosition; // +0x4C0
    float positionUpdateTimer;     // +0x4D0
    int pad4D4[3];
};

typedef char CCSoundObjectPannable_lastListenerPosition_at_0x4C0
    [offsetof(CCSoundObjectPannable, lastListenerPosition) == 0x4C0 ? 1 : -1];
typedef char CCSoundObjectPannable_positionUpdateTimer_at_0x4D0
    [offsetof(CCSoundObjectPannable, positionUpdateTimer) == 0x4D0 ? 1 : -1];
