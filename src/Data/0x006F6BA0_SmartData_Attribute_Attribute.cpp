#include "SmartData/IAttribute.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)


namespace SmartData {
class NoMemberLookup {};
class ObserverNotification { public: virtual ~ObserverNotification(); };
template<class T, class L, class S, class N> class Attribute;
class InternalStorage { public: InternalStorage(const Attribute<ECBase::ECString, NoMemberLookup, InternalStorage, ObserverNotification>&); };

template<class T, class L, class S, class N> class Attribute : public IAttribute, public InternalStorage, public ObserverNotification {
public:
    int unk08;
    int value[7];
    Attribute(const Attribute&);
    virtual void* FindMember(unsigned int token);
    virtual ~Attribute();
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
    virtual int GetMemberCount();
    virtual void* CreateMemberIterator();
    virtual void vf48();
};
__forceinline InternalStorage::InternalStorage(const Attribute<ECBase::ECString, NoMemberLookup, InternalStorage, ObserverNotification>& src) {
    ((std::wstring*)((char*)this + 4))->std::basic_string<wchar_t>::basic_string(*(const std::wstring*)src.value);
    *(int*)this = 0;
}
}
// FUNCTION: 0x006F6BA0
template<>
SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(const Attribute& src) : InternalStorage(src) {}
