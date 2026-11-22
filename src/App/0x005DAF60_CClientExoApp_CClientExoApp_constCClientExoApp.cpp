#include <vector>
namespace std { template<> vector<unsigned int>::vector(const vector<unsigned int>&); }
#include "Messages/MessageReceiver.h"
// The observer header has a distinct receiver declaration.
#define MessageReceiver MessageObserverReceiver
#include "Messages/MessageObserver.h"
#undef MessageReceiver
namespace std {
template<> basic_string<wchar_t>::basic_string(const basic_string<wchar_t>&);
template<> basic_string<wchar_t>::~basic_string();
}
// Use the standard string supplied by <vector>'s dependencies.
#define STDWSTRING_H
#include "CKeyboardLCD.h"
#undef RegisterClass

namespace Messages {
class IObservable {
public:
    virtual ~IObservable() {}
    virtual void AddObserver(void* observer) = 0;
    virtual void RemoveObserver(void* observer) = 0;
    virtual void NotifyObservers(void* arg) = 0;
};
}
namespace Core { struct Vector; }
namespace Messages {
class Observable : public IObservable {
public:
    virtual ~Observable();
    virtual void AddObserver(void* observer);
    virtual void RemoveObserver(void* observer);
    virtual void NotifyObservers(void* arg);
    Core::Vector* observers;
};
}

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
template<class T> class ECDynArray {
public:
    ECDynArray(const ECDynArray& other);
    ~ECDynArray();
    int pad[4];
};
}
class ModuleInfo;

namespace SmartData {
template<class T> struct AttrSize { enum { value = 16 }; };
template<class T> struct AttrSize<ECBase::ECDynArray<T> > { enum { value = 0x1c }; };
template<> struct AttrSize<ECBase::ECString> { enum { value = 0x28 }; };

template<class T, class L, class S, class O> class Attribute {
public:
    Attribute(const Attribute& other);
    virtual void vf0();
    ~Attribute();
    char padA[AttrSize<T>::value - 4];
};
template<class L, class S, class O> class Attribute<bool, L, S, O> {
public:
    Attribute(const Attribute& other) throw();
    virtual void vf0();
    ~Attribute();
    char padA[12];
};
}

namespace SmartData {
class IAttribute;
template<> class Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> {
public:
    virtual void* FindMember(unsigned int);
    virtual ~Attribute();
};
class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification>, public Messages::Observable {
public:
    SmartObject(const SmartObject& o);
    virtual ~SmartObject();
    char pad[0x58 - 0x28];
};
}

struct Fade { int v[8]; };

class CClientExoApp : public SmartData::SmartObject {
public:
    CClientExoApp(const CClientExoApp& o);
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~CClientExoApp();

    SmartData::Attribute<ECBase::ECDynArray<ModuleInfo*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr58;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr74;
    int f9c, fa0;
    std::wstring str_a4;
    int fc0, fc4, fc8, fcc, fd0, fd4;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> pausedFlag;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> secondPausedFlag;
    int ff8, ffc;
    unsigned char b100;
    int f104, f108, f10c, f110, f114, f118;
    CKeyboardLCD keyboard;
    int f14c, f150, f154, f158, f15c, f160;
    int pad164[3];
    float f170, f174, f178;
    int pad17c;
    float f180, f184, f188;
    int pad18c;
    int f190, f194, f198, f19c, f1a0, f1a4, f1a8, f1ac, f1b0, f1b4, f1b8, f1bc,
        f1c0, f1c4, f1c8, f1cc, f1d0, f1d4, f1d8, f1dc, f1e0, f1e4, f1e8;
    ECBase::ECDynArray<ECBase::ECString> v1ec;
    int f1fc, f200, f204, f208, f20c, f210;
    unsigned char b214;
    std::wstring str218;
    std::wstring str234;
    int f250, f254;
    ECBase::ECDynArray<ECBase::ECString> v258;
    ECBase::ECDynArray<ECBase::ECString> v268;
    ECBase::ECDynArray<ECBase::ECString> v278;
    ECBase::ECDynArray<ECBase::ECString> v288;
    unsigned char b298, b299;
    std::wstring str29c;
    int f2b8;
    Fade timeScale;
    std::vector<unsigned> timeScaleHolds;
};

// FUNCTION: 0x005DAF60
CClientExoApp::CClientExoApp(const CClientExoApp& o)
    : SmartObject(o), attr58(o.attr58), attr74(o.attr74),
      f9c(o.f9c), fa0(o.fa0), str_a4(o.str_a4),
      fc0(o.fc0), fc4(o.fc4), fc8(o.fc8), fcc(o.fcc), fd0(o.fd0), fd4(o.fd4),
      pausedFlag(o.pausedFlag), secondPausedFlag(o.secondPausedFlag),
      ff8(o.ff8), ffc(o.ffc), b100(o.b100),
      f104(o.f104), f108(o.f108), f10c(o.f10c), f110(o.f110), f114(o.f114), f118(o.f118),
      keyboard(o.keyboard),
      f14c(o.f14c), f150(o.f150), f154(o.f154), f158(o.f158), f15c(o.f15c), f160(o.f160),
      f170(o.f170), f174(o.f174), f178(o.f178), f180(o.f180), f184(o.f184), f188(o.f188),
      f190(o.f190), f194(o.f194), f198(o.f198), f19c(o.f19c), f1a0(o.f1a0), f1a4(o.f1a4),
      f1a8(o.f1a8), f1ac(o.f1ac), f1b0(o.f1b0), f1b4(o.f1b4), f1b8(o.f1b8), f1bc(o.f1bc),
      f1c0(o.f1c0), f1c4(o.f1c4), f1c8(o.f1c8), f1cc(o.f1cc), f1d0(o.f1d0), f1d4(o.f1d4),
      f1d8(o.f1d8), f1dc(o.f1dc), f1e0(o.f1e0), f1e4(o.f1e4), f1e8(o.f1e8),
      v1ec(o.v1ec),
      f1fc(o.f1fc), f200(o.f200), f204(o.f204), f208(o.f208), f20c(o.f20c), f210(o.f210),
      b214(o.b214), str218(o.str218), str234(o.str234), f250(o.f250), f254(o.f254),
      v258(o.v258), v268(o.v268), v278(o.v278), v288(o.v288),
      b298(o.b298), b299(o.b299), str29c(o.str29c), f2b8(o.f2b8),
      timeScale(o.timeScale), timeScaleHolds(o.timeScaleHolds)
{
}
