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

namespace SmartData {
class NoMemberLookup {};
class InternalStorage {};
class ObserverNotification { public: ObserverNotification() {} virtual ~ObserverNotification() {} };
class IAttribute {
public:
    IAttribute(void* other) { int* p = (int*)this; p[3] = ((int*)other)[3]; p[2] = 0; }
    int unk8;
    int unkC;
    virtual void FindMember();
    virtual ~IAttribute();
};
template<class T, class L, class S, class N> class Attribute : public IAttribute, public N {
public:
    Attribute(const Attribute& other) throw();
    virtual void FindMember();
    virtual ~Attribute() {}
};
template<> Attribute<unsigned int, NoMemberLookup, InternalStorage, ObserverNotification>::Attribute(const Attribute& other) throw();
}

typedef SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> Attr;
// FUNCTION: 0x00767CE0 std::_Uninit_fill_n<SmartData::Attribute<unsigned int,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> *,unsigned int,SmartData::Attribute<unsigned int,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>,std::allocator<SmartData::Attribute<unsigned int,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>>>
void* g = (void*)(void(*)(Attr*, unsigned int, const Attr&, std::allocator<Attr>&, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag))&std::_Uninit_fill_n<Attr*, unsigned int, Attr, std::allocator<Attr> >;
