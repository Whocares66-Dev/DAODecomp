// Candidate for 0x00524710 GUI::GUISystem::GUISystem(const GUISystem&).

#include <windows.h>
#include <xstring>

// The original caller maintains an unwind state across the string destructor.
#define throw(...)
#pragma optimize("", off)
#include "ECBase/ECString.h"
#pragma optimize("", on)
#undef throw
#undef GetClassInfo
#undef RegisterClass
#include "Messages/MessageObserver.h"
// These two slots have concrete IAttribute implementations in this binary.
// Retain their header signatures while consuming the legacy pure specifiers.
#define HasMember(...) HasMember(__VA_ARGS__); static const int hasMemberPureSpecifier
#define GetMemberId(...) GetMemberId(__VA_ARGS__); static const int getMemberIdPureSpecifier
#include "SmartData/IAttribute.h"  // verified class header (tools/adopt.py)
#undef GetMemberId
#undef HasMember
#include <map>

template<> std::vector<unsigned int>::vector(unsigned int count);

// These standalone headers also describe the bases supplied by MessageObserver.h.
namespace ReceiverDeclarations {
#include "Messages/MessageReceiver.h"
}
namespace ObserverDeclarations {
#include "Messages/Observer.h"
}

// Observable uses a private vector declaration and a partial Observer interface.
#define std ObservableContainers
#define Observer ObservableObserver
#include "Messages/Observable.h"
#undef Observer
#undef std
namespace ECBase { template<class T> class ECHashParams {}; template<class K, class V, class P> class ECHashMap {}; }
namespace SmartData {
class NoMemberLookup {}; class NamedMemberLookup {}; class InternalStorage {}; class ObserverNotification {};
template<class T, class A, class B, class C> class Attribute {
public: __declspec(nothrow) Attribute(const T& value); ~Attribute(); int pad[4];
};
template<> class Attribute<ECBase::ECString, NoMemberLookup, InternalStorage, ObserverNotification> {
public: Attribute(const std::wstring& value); ~Attribute(); int pad[10];
};
template<> class Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> : public IAttribute, public Messages::Observable {
public: virtual void* FindMember(unsigned int); virtual ~Attribute();
    virtual void AddMember(unsigned int key, void* value);
    virtual void RemoveMember(unsigned int key);
    virtual unsigned char SetMemberName(void* name, unsigned int key);
    virtual void* GetMemberName(unsigned int key);
    virtual void vf20();
    virtual void NotifyObservers();
    virtual void SetFromText(void* text);
    virtual void* GetTextInto(void* outText);
    virtual void* GetText(void* out);
    virtual double GetNumber();
    virtual int* GetTypeTag();
    virtual bool SetFromAttribute(void* other);
    virtual void* CreateMemberIterator();
    int pad[0x30 / 4];
};
class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> {
public: SmartObject(); virtual Messages::ClassInfo* GetClassInfo(); virtual void* Clone(); virtual void* RegisterClass(); virtual ~SmartObject();
};
}
class IGUISystem : public SmartData::SmartObject {};

namespace GUI {
    class ScaleformManager;
    class GUIScene;
    struct SceneMap : std::map<int, GUIScene*> {
        SceneMap() : field10(0) {}
        int field0C;
        int field10;
    };
    class GUISystem : public IGUISystem {
    public:
        GUISystem(const GUISystem& other);
        virtual Messages::ClassInfo* GetClassInfo();
        virtual void* Clone();
        virtual void* RegisterClass();
        virtual void RegisterMessageHandlers();
        virtual ~GUISystem();
        SceneMap scenes;                                                        // +0x58
        std::vector<unsigned int> cachedSceneIds;                                 // +0x6c
        bool guiVisible;                                                          // +0x7c
        int field80;                                                              // +0x80
        SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> field84;  // +0x84
        SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> fieldAC;               // +0xac
        SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> fieldBC;               // +0xbc
        SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> fieldCC;              // +0xcc
        int fieldDC;                                                              // +0xdc
        SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> fieldE0;              // +0xe0
        int rectLeft, rectTop, rectRight, rectBottom;                             // +0xf0..
        int field100;                                                             // +0x100
        std::wstring field104;                                                    // +0x104
        ScaleformManager* scaleformManager;                                       // +0x120
        SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> field124;              // +0x124
    };
}

// FUNCTION: 0x00524710
GUI::GUISystem::GUISystem(const GUISystem& other)
    : IGUISystem(), scenes(), cachedSceneIds(0), guiVisible(true), field80(0),
      field84(std::wstring()), fieldAC(0), fieldBC(0), fieldCC(false), fieldDC(0),
      fieldE0(false), rectLeft(0), rectTop(0), rectRight(0), rectBottom(0),
      field104(), scaleformManager(0), field124(false)
{
}






