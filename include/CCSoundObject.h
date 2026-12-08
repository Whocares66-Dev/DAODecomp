#pragma once
// CCSoundObject: the area's placed sound, 0x4B0 bytes (CCArea::ReadSoundList
// 0x0067DA40: push 0x4B0 at 0x0067DB21, then the constructor 0x007C1F10), on
// CCObject. RTTI CCSoundObject (typeinfo 0x00C109D4), vftable 0x00B2208C (113
// slots: CCObject's 112, then CreateEventInstance). Fields from the constructor
// and the address library's structs rows.
#include <stddef.h>
#include "CCObject.h"
#include "ECBase/ECString.h"
namespace Gff4 { class RootedFile; }

class CCArea;
class SoundEventInstance;

class CCSoundObject : public CCObject
{
  public:
    CCSoundObject(int objectId); // 0x007C1F10
    virtual ~CCSoundObject();    // 0x007C27A0 (deleting: 0x007C2EC0)
    // CCObject's slots CCSoundObject overrides
    virtual void SaveToStruct(Gff4::BlockRef *saveBlock); // slot 21, 0x007C2970
    virtual int ReadFields(CResGFF *gff, unsigned int *gffStruct,
                           unsigned int flags); // slot 23, 0x007C21C0
    virtual void OnPositionChanged(const Math::Vector4f *position,
                                   int flag); // slot 31, 0x007C2010
    virtual void OnOrientationChanged();      // slot 32, 0x007C2040
    virtual void RemoveFromArea();            // slot 63, 0x007C2710
    // Slot 80, 0x007C2090: virtual override of CCObject::SetActive(unsigned char)
    // (must keep name SetActive to preserve vtable slot 80). Unlike CCObject::SetActive,
    // this does NOT touch `active` (+0x4A0); semantically it is SetInWorld — it writes
    // `inWorld` (+0x4A2) and creates/destroys `eventInstance` (called by
    // CCArea::SetSoundsAndMusicActive). For the sound's active/playing toggle (+0x4A0),
    // see the non-virtual overload SetActive(bool) below (0x007C2190).
    virtual void SetActive(unsigned char inWorld); // slot 80, 0x007C2090 (sets inWorld)
    virtual void RestoreState();                   // slot 86, folded Stub::NoOp 0x005BDCF0
    virtual CCSoundObject *AsSoundObject()         // CGameObject slot 16: Stub::ReturnThis 0x0079AF30
    {
        return this;
    }
    virtual void Update();           // slot 87, folded Stub::NoOp 0x005BDCF0
    virtual void AIUpdate(float dt); // slot 88, 0x007C2150
    // its own slot
    virtual int CreateEventInstance(); // slot 112, 0x007C23D0 (BOOL: the override
                                       // keeps the whole eax)

    void Stop();                                            // 0x007C1FF0
    void Play();                                            // 0x007C20F0
    void SetAddToAreaFlag(bool flag);                       // 0x007C2060
    void SetActive(bool active);                            // 0x007C2190
    int LoadFromAreaStruct(CResGFF *gff, unsigned int *gffStruct);     // 0x007C2880
    int LoadFromSaveStruct(void *saveStruct);               // 0x007C2BE0
    void AddToArea(CCArea *area);                             // 0x007C3110
    static unsigned int __cdecl SaveTemplate(Gff4::RootedFile *schema); // 0x007C3170

    SoundEventInstance *eventInstance; // +0x440
    ECBase::ECString sound;            // +0x444
    ECBase::ECString reverbPreset;     // +0x460
    float volume;                      // +0x47C
    float pitch;                       // +0x480
    int fadeInMs;                      // +0x484
    int fadeOutMs;                     // +0x488
    float maxDistanceMult;             // +0x48C
    float coneInside;                  // +0x490
    float coneOutside;                 // +0x494
    float coneVolume;                  // +0x498
    int priority;                      // +0x49C
    unsigned char active;              // +0x4A0
    unsigned char playingAsked;        // +0x4A1
    unsigned char inWorld;             // +0x4A2
    unsigned char occludable;          // +0x4A3
    unsigned char field_0x4a4;         // +0x4A4
    unsigned char pad4A5[3];
    int pad4A8[2];
};

typedef char CCSoundObject_eventInstance_at_0x440[offsetof(CCSoundObject, eventInstance) == 0x440 ? 1 : -1];
typedef char CCSoundObject_volume_at_0x47C[offsetof(CCSoundObject, volume) == 0x47C ? 1 : -1];
typedef char CCSoundObject_active_at_0x4A0[offsetof(CCSoundObject, active) == 0x4A0 ? 1 : -1];
typedef char CCSoundObject_size_0x4B0[sizeof(CCSoundObject) == 0x4B0 ? 1 : -1];
