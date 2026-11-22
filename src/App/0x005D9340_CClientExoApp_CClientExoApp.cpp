// Candidate for 0x005D9340 CClientExoApp::~CClientExoApp.

// MessageObserver.h includes its own receiver and observer declarations.
namespace ReceiverHeader {
#include "Messages/MessageReceiver.h"
}
#include "Messages/MessageObserver.h"

// These specializations are supplied out of line in the executable.
namespace std {
template<> basic_string<wchar_t>::~basic_string();
template<> vector<wstring>::~vector();
template<> void vector<void*>::_Tidy() throw();
}

// Keep Observer.h's single-parameter vector separate from the MSVC STL.
#define std ObserverContainers
#define Observer StandaloneObserver
#include "Messages/Observer.h"
#undef Observer
#undef std

// The STL included by MessageObserver.h already provides std::wstring.
#define STDWSTRING_H
#include "CKeyboardLCD.h"
#undef GetClassInfo
#undef RegisterClass

namespace SmartData {
struct NoMemberLookup {};
struct InternalStorage {};
struct ObserverNotification {};
struct IndexedPointerMemberLookup {};
struct NamedMemberLookup {};
}

namespace ECBase {
class ECString;
template<class T> class ECHashParams;
template<class K, class V, class P> class ECHashMap;
}

namespace SmartData {
template<class T> struct AttrSize { enum { value = 16 }; };
template<class T> struct AttrSize<ECBase::ECDynArray<T> > { enum { value = 0x1c }; };
template<> struct AttrSize<ECBase::ECString> { enum { value = 0x30 }; };

template<class T, class L, class S, class O> class Attribute {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    void* GetAddress_0xC();
    ~Attribute();
    char pad[AttrSize<T>::value - 4];
};
}

class SaveGame {
public:
    ~SaveGame();
};

void __cdecl operator_delete(void* p);

namespace SmartData {
class IAttribute;
template<> class Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> {
public:
    virtual void FindMember();
    virtual ~Attribute();
};
class AttrHashBase2 {
public:
    virtual ~AttrHashBase2();
};
class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification>, public AttrHashBase2 {
public:
    virtual void* GetOwner();
    virtual ~SmartObject();
    char pad[0x58 - 0x24];
};
}

class CClientExoApp : public SmartData::SmartObject {
public:
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~CClientExoApp();

    SmartData::Attribute<ECBase::ECDynArray<void*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr58;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr74;
    std::wstring str_a4;
    int padA4[6];
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> pausedFlag;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> secondPausedFlag;
    int padF8[9];
    CKeyboardLCD keyboard;
    SaveGame* saveGame;
    int pad150[39];
    std::vector<std::wstring> v1ec;
    int pad1fc[7];
    std::wstring str218;
    std::wstring str234;
    int pad250[2];
    std::vector<std::wstring> v258;
    std::vector<std::wstring> v268;
    std::vector<std::wstring> v278;
    std::vector<std::wstring> v288;
    int pad298;
    std::wstring str29c;
    int pad2b8;
    int timeScale[8];
    std::vector<void*> timeScaleHolds;
};

// FUNCTION: 0x005D9340
CClientExoApp::~CClientExoApp()
{
    ((ECBase::ECDynArray<void*>*)attr58.GetAddress_0xC())->Clear(false);
    attr58.vf9();
    SaveGame* sg = saveGame;
    if (sg != 0) {
        sg->~SaveGame();
        operator_delete(sg);
        saveGame = 0;
    }
}


