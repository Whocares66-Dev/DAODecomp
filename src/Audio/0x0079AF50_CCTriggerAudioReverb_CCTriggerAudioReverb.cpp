#include <string>
#include <vector>
#include "CCObject.h"
#include "CClientExoApp.h"
#include "AIMaster.h"
#include <string>
namespace std {
template<> basic_string<wchar_t>::~basic_string();
}
class Attr38 {
public:
    virtual ~Attr38();
    int pad[0xD];
};
namespace Core {
template<class T>
struct ListBase {
    void ListRemoveValue(const T* value);
};
}
class SEffectsHolderBase {
public:
    virtual ~SEffectsHolderBase();
    int pad[0x3D0 / 4 - 1];
};

class CCTrigger : public CCObject {
public:
    virtual int RestoreState();                   // folded stub 0x005BDCF0
    virtual int Update();                         // 0x00798DB0
    virtual int ContainsPoint(void* point);
    virtual void RaiseEnterOrExitEvent(unsigned char enter, int a, int b, void*otherObject, unsigned char runNow);
    virtual void RemoveFromArea();
    virtual void SetLocation(CCArea *area, void*position, int flag);
    virtual ~CCTrigger();
    int pad0[(0x510 - sizeof(CCObject)) / 4];
};

class CCTriggerAudioReverb : public CCTrigger {
public:
    virtual void LoadFromStruct(void*gff4Struct);
    std::wstring reverbString;
    int pad[(0x530 - 0x510 - sizeof(std::wstring)) / 4];
    virtual ~CCTriggerAudioReverb();
    virtual void SaveToStruct(void* saveBlock);
    virtual int ReadFields(void* a1, void* a2, void* a3);
};

// FUNCTION: 0x0079AF50
CCTriggerAudioReverb::~CCTriggerAudioReverb()
{
    int area = this->GetArea();
    if (area != 0) {
        unsigned int v = CGameObject_data.Get();
        ((Core::ListBase<unsigned int>*)((char*)area + 0x12c))->ListRemoveValue(&v);
    }
}

