#include "SmartData/IAttribute.h"  // verified class header (tools/adopt.py)
namespace SmartData {
struct NoMemberLookup {};
struct IndexedPointerMemberLookup {};
struct InternalStorage {};
struct ObserverNotification {};

template <class T, class L, class S, class N>
class Attribute {
public:
    Attribute(const Attribute& other);
    ~Attribute();
    char pad0[0x10];
};
}

namespace GUI {
class MessageReceiverStub {
public:
    virtual void GetClassInfo();
    virtual void* Clone();
    virtual void RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~MessageReceiverStub();
    int unk4;
};

class ObserverStub {
public:
    virtual void OnNotify(void* message) = 0;
    virtual void OnNotifierDestroyed(void* attribute);
    virtual ~ObserverStub();
    char pad4[0x10];
};

}
namespace ECBase {
template <class K, class V, class P> struct ECHashMap {};
template <class K> struct ECHashParams {};
}
namespace SmartData {

struct NamedMemberLookup {};
template <class T, class S, class N>
class Attribute<T, NamedMemberLookup, S, N> {
public:
    virtual void FindMember();
    virtual ~Attribute();
};
}
namespace GUI {
typedef SmartData::Attribute<ECBase::ECHashMap<unsigned int,SmartData::IAttribute*,ECBase::ECHashParams<unsigned int> >,SmartData::NamedMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> AttrStub;

class BaseEStub {
public:
    virtual ~BaseEStub();
};

class GUIScene : public MessageReceiverStub, public ObserverStub, public AttrStub, public BaseEStub {
public:
    GUIScene(const GUIScene& other);
    virtual void OnNotify(void* message);
    virtual ~GUIScene();
    char pad0[0xc0 - 0x24];
};

class GUICrafting : public GUIScene {
public:
    GUICrafting(const GUICrafting& other);
    virtual void GetClassInfo();
    virtual void* Clone();
    virtual void RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~GUICrafting();
    virtual void OnShow();
    virtual void Close();

    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> GUICrafting_data;
    SmartData::Attribute<void*, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> field_0xD0;
};
}

// FUNCTION: 0x00727640
GUI::GUICrafting::GUICrafting(const GUICrafting& src)
    : GUIScene(src), GUICrafting_data(src.GUICrafting_data), field_0xD0(src.field_0xD0)
{
}
