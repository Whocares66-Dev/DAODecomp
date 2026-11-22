#include "ECBase/ECString.h"
#undef GetClassInfo
#undef RegisterClass

// The paperdoll callback at 0x00738860 identifies the unnamed interface slot.
#define _purecall OnPaperdollChanged
#include "GUI/IPaperdollLister.h"
#undef _purecall
#include "Messages/MessageObserver.h"

// MessageObserver.h supplies the receiver and observer definitions for this hierarchy.
// Isolate the standalone variants while retaining ECBase::ECDynArray's symbol names.
namespace Standalone {
#include "Messages/MessageReceiver.h"
}
#define Messages StandaloneMessages
#define std ObserverStorage
#include "Messages/Observer.h"
#undef std
#undef Messages

class unk_ptr;
namespace ECBase {
template<class T> class ECHashParams {};
template<class K, class V, class P> class ECHashMap {};
template<> class ECDynArray<unk_ptr> : public std::vector<unk_ptr*> {
public:
    void DestroyAll(char freeStorage);
};
}
inline GUI::IPaperdollLister::~IPaperdollLister() {}
namespace GUI {
template<class T> class AppearanceSlider;
class AppearanceSliderGroup;
}

namespace GUI {
class GUIPaperdoll {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual ~GUIPaperdoll();
    void UnregisterToken();
};
}
using GUI::GUIPaperdoll;

class IUnk150 {
public:
    virtual void v0();
    virtual void v1();
    virtual ~IUnk150();
};

namespace SmartData {
class NoMemberLookup {};
class InternalStorage {};
class ObserverNotification {};
class IndexedPointerMemberLookup {};
class NamedMemberLookup {};
class IAttribute;

template<class T, class L, class S, class N>
class Attribute {
public:
    Attribute(void* other);
    ~Attribute();
};

template<>
class Attribute<bool, NoMemberLookup, InternalStorage, ObserverNotification> {
public:
    int pad[0x10 / 4];
    Attribute(void* other);
    ~Attribute();
};

template<>
class Attribute<ECBase::ECString, NoMemberLookup, InternalStorage, ObserverNotification> {
public:
    int pad[0x28 / 4];
    Attribute(void* other);
    ~Attribute();
};

template<>
class Attribute<ECBase::ECDynArray<GUI::AppearanceSliderGroup*>, IndexedPointerMemberLookup, InternalStorage, ObserverNotification> {
public:
    int pad[0x1c / 4];
    Attribute(void* other);
    ~Attribute();
};

template<>
class Attribute<ECBase::ECDynArray<GUI::AppearanceSlider<float>*>, IndexedPointerMemberLookup, InternalStorage, ObserverNotification> {
public:
    int pad[0x1c / 4];
    Attribute(void* other);
    ~Attribute();
    ECBase::ECDynArray<unk_ptr>* GetAddress_0xC();
};
}


namespace SmartData {
template<>
class Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> {
public:
    virtual void* FindMember();
    virtual ~Attribute();
};

class AttributeHashInner {
public:
    virtual ~AttributeHashInner();
    int pad[(0x38 - 4) / 4];
};

class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification>, public AttributeHashInner {
public:
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
};
}

namespace GUI {
class GUIScene : public SmartData::SmartObject {
public:
    GUIScene(const GUIScene& other);
    virtual void OnShow();
    virtual void Close();
    virtual void Hide();
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~GUIScene();
    virtual void OnNotify(void* attribute);
    char pad[0xc0 - 0x58];
};

class GUICharGenBase : public GUIScene {
public:
    GUICharGenBase(const GUICharGenBase& other) : GUIScene(other), unkC0(other.unkC0) {}
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual void OnShow();
    virtual void Close();
    int unkC0;
};

class GUICharGen : public GUICharGenBase, public IPaperdollLister {
public:
    GUICharGen(const GUICharGen& other);
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~GUICharGen();
    virtual void OnShow();
    virtual void Close();
    virtual void OnPaperdollChanged();
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attrC8;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attrD8;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attrE8;
    GUIPaperdoll* paperdoll110;
    int unk114;
    SmartData::Attribute<ECBase::ECDynArray<AppearanceSliderGroup*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr118;
    SmartData::Attribute<ECBase::ECDynArray<AppearanceSlider<float>*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr134;
    IUnk150* unk150;
};
}

// FUNCTION: 0x00739730
GUI::GUICharGen::~GUICharGen()
{
    if (paperdoll110 != 0) {
        paperdoll110->UnregisterToken();
        delete paperdoll110;
    }
    if (unk150 != 0) {
        delete unk150;
    }
    attr134.GetAddress_0xC()->DestroyAll(0);
}




