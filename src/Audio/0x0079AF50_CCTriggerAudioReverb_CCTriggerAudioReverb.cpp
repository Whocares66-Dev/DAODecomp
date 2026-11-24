#include <string>
#include <vector>
#include "CCObject.h"
#include "CClientExoApp.h"
#include "AIMaster.h"
#include <string>
#include "CCTriggerAudioReverb.h"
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



// FUNCTION: 0x0079AF50
CCTriggerAudioReverb::~CCTriggerAudioReverb()
{
    CCArea* area = this->GetArea();
    if (area != 0) {
        unsigned int v = CGameObject_data.Get();
        ((Core::ListBase<unsigned int>*)((char*)area + 0x12c))->ListRemoveValue(&v);
    }
}

