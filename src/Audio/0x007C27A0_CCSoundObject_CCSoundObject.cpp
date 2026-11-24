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
#include "CCSoundObject.h"
extern unsigned char DAT_00B59404;
class SoundEventInstance {
public:
    void Stop(unsigned char immediate);
    ~SoundEventInstance();
};
void RemoveFromArea();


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

