#include <vector>
#include <list>
#include <map>
#include <set>
#include <deque>
#include <string>
#include <algorithm>
#include <memory>
#include <utility>
#include <hash_map>
#include "SmartData/IAttribute.h"  // verified class header (tools/adopt.py)

namespace SmartData {
class NoMemberLookup {};
class InternalStorage {};
class ObserverNotification { public: ObserverNotification() {} virtual ~ObserverNotification() {} };
template<class T, class L, class S, class N> class Attribute : public IAttribute, public N {
public:
    Attribute(const Attribute& other) throw();
    int unk8;
    int unkC;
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
    virtual ~Attribute() {}
};
template<> Attribute<unsigned int, NoMemberLookup, InternalStorage, ObserverNotification>::Attribute(const Attribute& other) throw();
}

typedef SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> Attr;
// FUNCTION: 0x00767CE0 std::_Uninit_fill_n<SmartData::Attribute<unsigned int,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> *,unsigned int,SmartData::Attribute<unsigned int,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>,std::allocator<SmartData::Attribute<unsigned int,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>>>
void* g = (void*)(void(*)(Attr*, unsigned int, const Attr&, std::allocator<Attr>&, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag))&std::_Uninit_fill_n<Attr*, unsigned int, Attr, std::allocator<Attr> >;
