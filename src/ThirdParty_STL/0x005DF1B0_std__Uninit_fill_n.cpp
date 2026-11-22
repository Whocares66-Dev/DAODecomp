#include "ECBase/ECString.h"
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
struct NoMemberLookup {};
struct InternalStorage {};
class ObserverNotification { public: virtual ~ObserverNotification(); };

template<class T, class L, class S, class N> class Attribute;
template<> class Attribute<ECBase::ECString, NoMemberLookup, InternalStorage, ObserverNotification> : public IAttribute, public InternalStorage, public ObserverNotification {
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
    int unk08;
    int value[7];
};
}
typedef SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> Attr;
template __declspec(noinline) void std::allocator<Attr>::destroy(Attr*);
// FUNCTION: 0x005DF1B0 std::_Uninit_fill_n<SmartData::Attribute<ECBase::ECString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>*>
void* g_0_1 = (void*)(void(*)(Attr*,unsigned int,const Attr&,std::allocator<Attr>&,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Uninit_fill_n<Attr*,unsigned int,Attr,std::allocator<Attr> >;



