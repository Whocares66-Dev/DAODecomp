#include <string>
#include <vector>
#include "CCObject.h"
#include "CClientExoApp.h"
#include "AIMaster.h"
// These headers carry independent, incompatible legacy support declarations.
#include "Gff4/TypeWord.h"
namespace EffectDeclarations {
namespace Gff4 { using ::Gff4::TypeWord; }
#include "EffectsHolder.h"
}
template<> __declspec(noinline) std::basic_string<wchar_t>::basic_string();

class CCTrigger : public CCObject {
public:
    virtual int RestoreState();                   // folded stub 0x005BDCF0
    virtual int Update();                         // 0x00798DB0
    virtual int ContainsPoint(void* point);
    virtual void RaiseEnterOrExitEvent(unsigned char enter, int a, int b, void*otherObject, unsigned char runNow);
    virtual void RemoveFromArea();
    virtual void SetLocation(CCArea *area, void*position, int flag);
    CCTrigger();
    int pad[0xD0 / 4];
};

class CCTriggerAudioReverb : public CCTrigger {
public:
    virtual void LoadFromStruct(void*gff4Struct);
    virtual void SaveToStruct(void* saveBlock);
    virtual int ReadFields(void* a1, void* a2, void* a3);
    std::wstring reverbString;
    int priority;
    CCTriggerAudioReverb();
    virtual ~CCTriggerAudioReverb();
};
// FUNCTION: 0x0079B340
CCTriggerAudioReverb::CCTriggerAudioReverb() { priority = 0; }
