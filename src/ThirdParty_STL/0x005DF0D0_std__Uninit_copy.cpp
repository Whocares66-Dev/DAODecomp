#include "ECBase/ECString.h"
#include "SmartData/IAttribute.h"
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
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#include "SmartData/IAttribute.h"  // verified class header (tools/adopt.py)

namespace SmartData {
class NoMemberLookup {};
class ObserverNotification { public: virtual ~ObserverNotification(); };

template<class T, class L, class S, class N> class Attribute;
class InternalStorage { public: InternalStorage(const Attribute<ECBase::ECString,NoMemberLookup,InternalStorage,ObserverNotification>&); };
template<class T, class L, class S, class N> class Attribute : public IAttribute, public InternalStorage, public ObserverNotification { public: int unk08; T value;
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
virtual bool SetFromAttribute(void* other); };
}
typedef SmartData::Attribute<ECBase::ECString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> Attr;
// FUNCTION: 0x005DF0D0 std::_Uninit_copy<SmartData::Attribute<ECBase::ECString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>*>
template Attr* std::_Uninit_copy(Attr*,Attr*,Attr*,std::allocator<Attr>&,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag);

