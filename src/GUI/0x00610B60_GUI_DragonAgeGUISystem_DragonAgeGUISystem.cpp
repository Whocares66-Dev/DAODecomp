#include "ECBase/ECString.h"
#undef GetClassInfo
#undef RegisterClass
#include "Messages/MessageObserver.h"
// These standalone views conflict with the bases embedded in MessageObserver.
namespace StandaloneMessageHeaders {
#include "Messages/Observer.h"
#include "Messages/MessageReceiver.h"
}
namespace std {
template<> basic_string<unsigned short>::~basic_string();
template<> void vector<void*, allocator<void*> >::_Tidy() throw();
}

namespace SmartData {
class NoMemberLookup {};
class InternalStorage {};
class ObserverNotification {};
class IndexedPointerMemberLookup {};
class PointerMemberLookup {};
}
class ObjectIDMemberLookup {};

class VObj {
public:
    virtual void vf0();
    virtual void vf4();
    virtual void vf8();
    virtual void vfC();
    virtual void vf10(int x);
};

namespace SmartData {
template <class T, class L, class S, class N> class Attribute {
public:
    VObj* Get();
    ~Attribute();
    int pad[4];
};
}

namespace ECBase {
class unk_ptr;
template <class T> class ECDynArray {
public:
    void DestroyAll(char freeStorage);
};

}

namespace GUI {
class HighlightInfo;
class DragData;
}

class Stub {
public:
    void* GetAddress_0xC();
};

namespace ECBase { template<class T> class ECHashParams {}; template<class K, class V, class P> class ECHashMap {}; }
namespace SmartData { class IAttribute; class NamedMemberLookup {};
template<> class Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> {
public:
    virtual void FindMember();
    virtual ~Attribute();
};
} 
class Base20 {
public:
    virtual ~Base20();
    int pad[0xd];
};

class SmartObject : public Messages::MessageObserver, public SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>, public Base20 {
public:
    virtual ~SmartObject();
};

class IGUISystem : public SmartObject {
public:
    virtual ~IGUISystem();
};

namespace GUI {
class GUISystem : public IGUISystem {
public:
    virtual ~GUISystem();
    int pad[(0x138 - 0x58) / 4];
};

class DragonAgeGUISystem : public GUISystem {
public:
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~DragonAgeGUISystem();
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr138;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr148;
    int pad158;
    SmartData::Attribute<unsigned int, ObjectIDMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr15c;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr16c;
    int pad17c[6];
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr194;
    SmartData::Attribute<GUI::DragData*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr1a4;
    SmartData::Attribute<ECBase::ECDynArray<GUI::HighlightInfo*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr1b4;
    int pad1c4[4];
    std::vector<void*> fullScreenRing;
    std::vector<void*> fullScreens;
    unsigned int followerForGui;
    bool mainInterfaceOn;
    bool popupPending;
    bool dialogBoxUp;
    std::basic_string<unsigned short> str1fc;
    std::basic_string<unsigned short> str218;
    int pad234;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr238;
    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr248;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr258;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr268;
};
}

// FUNCTION: 0x00610B60
GUI::DragonAgeGUISystem::~DragonAgeGUISystem()
{
    ((ECBase::ECDynArray<ECBase::unk_ptr>*)((Stub*)&attr1b4)->GetAddress_0xC())->DestroyAll(0);
    VObj* p = attr1a4.Get();
    if (p != 0) {
        p->vf10(1);
    }
}



