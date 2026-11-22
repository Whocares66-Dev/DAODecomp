#include "Messages/MessageObserver.h"
#include "ECBase/ECString.h"
#undef GetClassInfo
#undef RegisterClass
// These slots have out-of-line IAttribute implementations in src/Data/IAttribute.cpp.
#define INHERITED_SLOT(method, args) method args; static const int method##PureSpecifier
#define HasMember(id) INHERITED_SLOT(HasMember, (id))
#define GetMemberId(name) INHERITED_SLOT(GetMemberId, (name))
#include "SmartData/IAttribute.h"
#undef GetMemberId
#undef HasMember
#undef INHERITED_SLOT
// Preserve the standalone observer's ECDynArray declaration without colliding
// with MessageObserver's standard-vector observer base.
#define Observer StandaloneObserver
#define std ObserverContainers
#include "Messages/Observer.h"
#undef std
#undef Observer
namespace StandaloneMessageHeaders {
#include "Messages/MessageReceiver.h"
}
class GUIISOEntry;

namespace ECBase {

template <class K, class V, class P> class ECHashMap {};
template <class K> class ECHashParams {};
}

namespace SmartData {
class NoMemberLookup {};
class NamedMemberLookup {};
class IndexedPointerMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

class Observable {
public:
    virtual ~Observable();
    int pad[2];
};

template <class T, class L, class S, class N>
class Attribute : public IAttribute, public Observable {
public:
    ~Attribute();
    virtual void* FindMember(unsigned int token);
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
};
}

namespace SmartData {
class SmartObject : public Messages::MessageObserver,
                    public Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> {
public:
    virtual ~SmartObject();
};
}

namespace GUI {
class GUIScene : public SmartData::SmartObject {
public:
    virtual ~GUIScene();
    virtual void OnNotify(void* attribute);
    int pad[(0xc0 - 0x2c) / 4];
};

typedef SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> AttrString;
typedef SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> AttrInt;
typedef SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> AttrBool;
typedef SmartData::Attribute<ECBase::ECDynArray<GUIISOEntry*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> AttrDyn;

class GUILogin : public GUIScene {
public:
    virtual ~GUILogin();
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    void ClearCountryList();
    void ClearLanguageList();

    AttrString s0c0;
    int p0[0x18 / 4];
    AttrString sE8;
    int p1[0x18 / 4];
    AttrString s110;
    int p2[0x18 / 4];
    AttrString s138;
    int p3[0x18 / 4];
    AttrString s160;
    int p4[0x18 / 4];
    AttrInt i188;
    AttrInt i198;
    AttrInt i1a8;
    AttrString s1b8;
    int p5[0x18 / 4];
    AttrInt i1e0;
    AttrInt i1f0;
    AttrInt i200;
    AttrBool b210;
    AttrBool b220;
    AttrString s230;
    int p6[0x18 / 4];
    AttrBool b258;
    AttrBool b268;
    AttrBool b278;
    AttrBool b288;
    AttrInt i298;
    AttrDyn d2a8;
    int p7[0x0c / 4];
    AttrDyn d2c4;
    int p8[0x0c / 4];
    AttrString s2e0;
};
}

// FUNCTION: 0x0061C760
GUI::GUILogin::~GUILogin() {
    ClearCountryList();
    ClearLanguageList();
}





