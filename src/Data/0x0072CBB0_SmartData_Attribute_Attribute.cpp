#include "SmartData/IAttribute.h"  // verified class header (tools/adopt.py)
namespace GUI { class ChampionshipScoreboardEntry; }
namespace ECBase { template<class T> class ECDynArray {}; }
#include <vector>
namespace SmartData {
class InternalStorage {};

template<class T> class __declspec(novtable) IndexedPointerMemberLookup : public IAttribute {
public:
 __forceinline IndexedPointerMemberLookup(const IndexedPointerMemberLookup& other) { ((std::vector<unsigned int>*)((char*)this+12))->std::vector<unsigned int>::vector(*(const std::vector<unsigned int>*)( (const char*)&other+12)); *(int*)((char*)this+8) = 0; }
 ~IndexedPointerMemberLookup() {}
};
class ObserverNotification { public: ObserverNotification() {} virtual ~ObserverNotification(); int unk04; };
template<class T, template<class> class L, class S, class N> class Attribute : public L<T>, public N {
public:
 Attribute(const Attribute& other);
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
 virtual int GetMemberCount();
 virtual void* CreateMemberIterator();
 virtual void vf48();
 virtual ~Attribute();
 int pad0C[3];
};
}
// FUNCTION: 0x0072CBB0
template<> SmartData::Attribute<ECBase::ECDynArray<GUI::ChampionshipScoreboardEntry*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(const Attribute& other) : SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<GUI::ChampionshipScoreboardEntry*> >(other) {}


