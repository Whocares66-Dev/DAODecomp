#include <string>
#include <vector>
#include "CCObject.h"
#include "CClientExoApp.h"
#include "AIMaster.h"
#include <string>
namespace std { template<> basic_string<wchar_t>::~basic_string(); }
#include <intrin.h>
#include "Gff4/TypeWord.h"
// Other matched SmartObject constructors inherit these two concrete methods.
// Turn the incorrect pure specifiers into static constants without changing layout.
// These headers carry different declarations for their dependencies.
// Isolate the alternate views while keeping the base classes used below.
#include "EffectMatcherVector.h"
extern unsigned char DAT_00B59404;
class SoundEventInstance {
public:
    void Stop(unsigned char immediate);
    ~SoundEventInstance();
};
void RemoveFromArea();

class CCSoundObject : public CCObject {
public:
    virtual void OnPositionChanged(int a1, int a2);
    virtual void OnOrientationChanged();
    virtual void SetActive(unsigned char active);
    virtual int AIUpdate(float arg);
    CCSoundObject(int objectId);
    virtual void SaveToStruct(void*);
    virtual int ReadFields(void*, void*, void*);
    virtual ~CCSoundObject();
    void RemoveFromArea();
    SoundEventInstance* eventInstance;
    std::wstring sound;
    std::wstring reverbPreset;
    int pad2[(0x48C - 0x47C) / 4];
    float maxDistanceMult;
    int pad3[(0x4A0 - 0x490) / 4];
    unsigned char active;
    unsigned char playingAsked;
    unsigned char inWorld;
    unsigned char occludable;
    unsigned char field_0x4a4;
};

// FUNCTION: 0x007C27A0
CCSoundObject::~CCSoundObject()
{
    RemoveFromArea();
    if (eventInstance != 0) {
        eventInstance->Stop(0);
        SoundEventInstance* p = eventInstance;
        if (p != 0) {
            p->~SoundEventInstance();
            ::operator delete(p);
            eventInstance = 0;
        }
    }
}

