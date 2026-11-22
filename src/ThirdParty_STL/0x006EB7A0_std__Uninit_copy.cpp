#include <memory>
#include <string>
#include "SmartData/IAttribute.h"  // verified class header (tools/adopt.py)
#define vector ObservableVector
#include "Messages/Observable.h"  // verified class header (tools/adopt.py)
#undef vector

struct TlkString {
    unsigned char unk00;
    int unk04;
    std::wstring unk08;
    unsigned char unk24, unk25, unk26;
};
namespace Messages {

}
namespace SmartData {
class NoMemberLookup {};
class InternalStorage; class ObserverNotification;
template<class T, class L, class S, class N> class Attribute;
class InternalStorage {
public:
    InternalStorage(const Attribute<TlkString, NoMemberLookup, InternalStorage, ObserverNotification>&);
};
class ObserverNotification : public Messages::Observable {
public:
    virtual ~ObserverNotification();
};
template<class T, class L, class S, class N> class Attribute;
template<> class Attribute<TlkString, NoMemberLookup, InternalStorage, ObserverNotification> : public IAttribute, public InternalStorage, public ObserverNotification {
public:
    Attribute(const Attribute&);
    virtual void* FindMember(unsigned int token);
    virtual int HasMember(unsigned int id);
    virtual void AddMember(unsigned int key, void* value);
    virtual void RemoveMember(unsigned int key);
    virtual unsigned char SetMemberName(void* name, unsigned int key);
    virtual unsigned int GetMemberId(void* name);
    virtual void* GetMemberName(unsigned int key);
    virtual void vf20();
    virtual void NotifyObservers();
    virtual void SetFromText(void* text);
    virtual void* GetTextInto(void* outText);
    virtual void* GetText(void* out);
    virtual double GetNumber();
    virtual int* GetTypeTag();
    virtual bool SetFromAttribute(void* other);
    virtual ~Attribute();
    int unk0C[10];
};
}
// FUNCTION: 0x006EB7A0 std::_Uninit_copy<SmartData::Attribute<TlkString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>*,SmartData::Attribute<TlkString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>*>
template SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>* std::_Uninit_copy(SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*, SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*, SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*, std::allocator<SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> >&, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);





