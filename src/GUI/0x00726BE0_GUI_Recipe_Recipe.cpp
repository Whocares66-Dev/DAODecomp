#include <windows.h>
#include <xstring>
// The recipe constructor calls the wide-string constructor out of line.
#define DAO_CONTENT_WSTRING_OPERATIONS
#define DAO_ADOPT_STORE_TYPES
#include "ECBase/ECString.h"

#undef GetClassInfo
#undef RegisterClass
#include "Messages/MessageObserver.h"
#include "SmartData/IAttribute.h"

#include "Messages/MessageReceiver.h"
#include "Messages/Observer.h"
#include "Messages/Observable.h"
#include "Messages/Private/ObserverArray.h"
namespace ECBase { template<class K> class ECHashParams {}; template<class K,class V,class P> class ECHashMap {}; }
namespace GUI { class Ingredient; }
namespace SmartData {
class NoMemberLookup {}; class NamedMemberLookup {}; class IndexedPointerMemberLookup {}; class InternalStorage {}; class ObserverNotification {};
template<class T,class L,class S,class N> class Attribute { public: Attribute(const T&) throw(); ~Attribute(); char data[16]; void* GetAddress_0xC(); };
template<> class Attribute<ECBase::ECString,NoMemberLookup,InternalStorage,ObserverNotification> { public: Attribute(void*); ~Attribute(); char data[40]; void* GetAddress_0xC(); };
template<> class Attribute<ECBase::ECDynArray<GUI::Ingredient*>,IndexedPointerMemberLookup,InternalStorage,ObserverNotification> { public: Attribute(void*); ~Attribute(); char data[28]; };
template<> class Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >,NamedMemberLookup,InternalStorage,ObserverNotification> : public IAttribute, public Messages::Observable { public: int unkC[12]; virtual void* FindMember(unsigned); virtual ~Attribute();

virtual void AddMember(unsigned,void*); virtual void RemoveMember(unsigned);
virtual unsigned char SetMemberName(void*,unsigned);
virtual void* GetMemberName(unsigned); virtual void vf20();
virtual void NotifyObservers(); virtual void SetFromText(void*);
virtual void* GetTextInto(void*); virtual void* GetText(void*);
virtual double GetNumber(); virtual int* GetTypeTag();
virtual bool SetFromAttribute(void*); virtual void* CreateMemberIterator(); };
typedef Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >,NamedMemberLookup,InternalStorage,ObserverNotification> MemberMap;
class SmartObject : public Messages::MessageObserver, public MemberMap { public: SmartObject(); virtual Messages::ClassInfo* GetClassInfo(); virtual void* Clone(); virtual int RegisterClass(); virtual ~SmartObject(); };
}
#pragma pack(push, 1)
class CResRef { public: CResRef(void*); int data[16]; unsigned char length; };
#pragma pack(pop)
struct RecipeResRefStorage { unsigned char pad0, pad1, pad2; CResRef value; __forceinline RecipeResRefStorage(void* s) : value(s) {} };
class ItemTemplate { public: static void ReadDisplay(CResRef*,void*,void*,void*,void*); };
namespace GUI {
using namespace SmartData;
class Recipe : public SmartObject { public:
Attribute<int,NoMemberLookup,InternalStorage,ObserverNotification> a58;
Attribute<unsigned,NoMemberLookup,InternalStorage,ObserverNotification> a68,a78;
Attribute<ECBase::ECString,NoMemberLookup,InternalStorage,ObserverNotification> a88;
Attribute<ECBase::ECDynArray<Ingredient*>,IndexedPointerMemberLookup,InternalStorage,ObserverNotification> list;
Attribute<ECBase::ECString,NoMemberLookup,InternalStorage,ObserverNotification> aCC,aF4,a11C,a144;
Attribute<int,NoMemberLookup,InternalStorage,ObserverNotification> a16C;
Attribute<bool,NoMemberLookup,InternalStorage,ObserverNotification> a17C;
Recipe(int,unsigned,unsigned,void*,void*); virtual ~Recipe(); };
}
#pragma inline_depth(0)
// FUNCTION: 0x00726BE0
GUI::Recipe::Recipe(int id,unsigned type,unsigned skill,void* name,void* product) : a58(id),a68(type),a78(skill),a88(name),list(&std::vector<Ingredient*>(0)),aCC(product),aF4(&std::wstring()),a11C(&std::wstring()),a144(&std::wstring()),a16C(0),a17C(false) {
#define REGISTER_MEMBER(label, member) { \
     std::wstring key(label); \
     unsigned hash = Crc32Wide(key._Myres >= 8 ? *(wchar_t**)key.buffer : key.buffer,key._Mysize); \
     static_cast<MemberMap*>(this)->AddMember(hash,&member); \
     static_cast<MemberMap*>(this)->SetMemberName(&key,hash); \
 }
 REGISTER_MEMBER(L"ID", a58)
 REGISTER_MEMBER(L"Type", a68)
 REGISTER_MEMBER(L"Skill", a78)
 REGISTER_MEMBER(L"Name", a88)
 REGISTER_MEMBER(L"Ingredients", list)
 REGISTER_MEMBER(L"ProductResRef", aCC)
 REGISTER_MEMBER(L"ProductName", aF4)
 REGISTER_MEMBER(L"ProductIcon", a11C)
 REGISTER_MEMBER(L"ProductDescription", a144)
 REGISTER_MEMBER(L"ProductAbilityID", a16C)
 REGISTER_MEMBER(L"HaveAllIngredients", a17C)
#undef REGISTER_MEMBER
 RecipeResRefStorage ref(product);
 ItemTemplate::ReadDisplay(&ref.value,aF4.GetAddress_0xC(),a11C.GetAddress_0xC(),a144.GetAddress_0xC(),a16C.GetAddress_0xC());
}


