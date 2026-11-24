#include <string>
#include <vector>
#include "CCObject.h"
#include "CClientExoApp.h"
#include "AIMaster.h"
// Candidate for 0x0079B550 CCTriggerAudioVolume::CCTriggerAudioVolume.
// These headers carry independent, incompatible legacy support declarations.

class CCTrigger : public CCObject {
public:
    virtual int RestoreState();                   // folded stub 0x005BDCF0
    virtual int Update();                         // 0x00798DB0
    virtual int ContainsPoint(void* point);
    virtual void RaiseEnterOrExitEvent(unsigned char enter, int a, int b, void*otherObject, unsigned char runNow);
    CCTrigger();
    int pad[0xD0 / 4];
};

class CCTriggerAudioReverb : public CCTrigger {
public:
    CCTriggerAudioReverb();
    int pad[(0x530 - 0x510) / 4];
};

template <class T>
class FixedArray {
public:
    FixedArray(unsigned int count);
    int pad[4];
};

class CCTriggerAudioVolume : public CCTriggerAudioReverb {
public:
    virtual void LoadFromStruct(void*gff4Struct);
    virtual void RemoveFromArea();
    virtual void SetLocation(CCArea *area, void*position, int flag);
    CCTriggerAudioVolume();
    virtual void SaveToStruct(void* saveBlock);
    virtual int ReadFields(void* a1, void* a2, void* a3);
    virtual ~CCTriggerAudioVolume();
    float unk530;
    float unk534;
    int unk538[4];
};

// FUNCTION: 0x0079B550
CCTriggerAudioVolume::CCTriggerAudioVolume()
{
    unk530 = 0.0f;
    ((FixedArray<unsigned int>*)unk538)->FixedArray<unsigned int>::FixedArray(0);
    unk534 = 4.0f;
}
