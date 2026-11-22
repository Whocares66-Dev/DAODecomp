// MessageObserver.h embeds a receiver declaration with ClassInfo-based virtuals.
#define MessageReceiver MessageObserverReceiver
#include "Messages/MessageObserver.h"  // verified class header (tools/adopt.py)
#undef MessageReceiver
#include "Messages/MessageReceiver.h"  // verified class header (tools/adopt.py)
#include "CGameObject.h"  // verified class header (tools/adopt.py)
#include <string>

namespace std {
template<> basic_string<wchar_t>::~basic_string();
}

namespace ECBase {
template<class T> class ECHashParams {};
template<class K, class V, class P> class ECHashMap {};
}
namespace SmartData {
class IAttribute; class NamedMemberLookup; class InternalStorage; class ObserverNotification;
template<> class Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> {
public:
    virtual void FindMember();
    virtual ~Attribute();
};
typedef Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> AttributeType;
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

namespace SmartData {
class SmartObject : public Messages::MessageObserver, public SmartData::AttributeType, public Attr38 {
public:
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
};
}

class CCObject : public CGameObject, public SmartData::SmartObject, public SEffectsHolderBase {
public:
    virtual ~CCObject();
    virtual unsigned char LoadPlacementFromStruct(void* gff4Struct, int b);
    virtual void GetDebugString(void* outString);
    int GetArea();
};

class CCTrigger : public CCObject {
public:
    virtual ~CCTrigger();
    int pad0[(0x510 - sizeof(CCObject)) / 4];
};

class CCTriggerAudioReverb : public CCTrigger {
public:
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

