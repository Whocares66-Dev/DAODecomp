#include <windows.h>
#include "ECBase/ECString.h"

#undef GetClassInfo
#undef RegisterClass
#include "Messages/MessageObserver.h"
#define DAO_ADOPT_STORE_TYPES
#include "SmartData/IAttribute.h"
#undef DAO_ADOPT_STORE_TYPES

#include "Messages/MessageReceiver.h"
#include "Messages/Observer.h"
#include "Messages/Observable.h"
#include "Messages/Private/ObserverArray.h"
namespace ECBase { template<class K> class ECHashParams {}; template<class K,class V,class P> class ECHashMap {}; }
namespace GUI { class Ingredient; }
namespace SmartData {
class NoMemberLookup {}; class NamedMemberLookup {}; class IndexedPointerMemberLookup {}; class InternalStorage {}; class ObserverNotification {};
template<class T,class L,class S,class N> class Attribute { public: Attribute(const T&) throw(); ~Attribute(); char data[16]; void* GetAddress_0xC(); };
template<> class Attribute<ECBase::ECString,NoMemberLookup,InternalStorage,ObserverNotification> { public: Attribute(const ECBase::ECString&); ~Attribute(); char data[40]; void* GetAddress_0xC(); };
template<> class Attribute<ECBase::ECDynArray<GUI::Ingredient*>,IndexedPointerMemberLookup,InternalStorage,ObserverNotification> { public: Attribute(void*); ~Attribute(); char data[28]; };
template<> class Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >,NamedMemberLookup,InternalStorage,ObserverNotification> : public IAttribute, public Messages::Observable { public: int unkC[12]; virtual void* FindMember(unsigned); virtual ~Attribute();

__forceinline void RegisterMember(ECBase::ECString key, void* member) {
    const unsigned hash = Crc32Wide(&key[0], key.size());
    AddMember(hash, member);
    SetMemberName(&key, hash);
}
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
class CResRef { public: CResRef(const ECBase::ECString&); int data[16]; unsigned char length; };
#pragma pack(pop)
struct RecipeResRefStorage { unsigned char pad0, pad1, pad2; CResRef value; __forceinline RecipeResRefStorage(const ECBase::ECString& s) : value(s) {} };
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
Recipe(int, unsigned, unsigned, const ECBase::ECString&, const ECBase::ECString&); virtual ~Recipe(); };
}
// The original invokes the vector count constructor and cleanup out of line.
template<> std::vector<GUI::Ingredient*>::vector(size_type);
template<> void std::vector<GUI::Ingredient*>::_Tidy();

// FUNCTION: 0x00726BE0
GUI::Recipe::Recipe(int id, unsigned type, unsigned skill, const ECBase::ECString& name,
                    const ECBase::ECString& product)
    : a58(id), a68(type), a78(skill), a88(name), list(&std::vector<Ingredient*>(0)),
      aCC(product), aF4(ECBase::ECString()), a11C(ECBase::ECString()), a144(ECBase::ECString()),
      a16C(0), a17C(false) {
    RegisterMember(L"ID", &a58);
    RegisterMember(L"Type", &a68);
    RegisterMember(L"Skill", &a78);
    RegisterMember(L"Name", &a88);
    RegisterMember(L"Ingredients", &list);
    RegisterMember(L"ProductResRef", &aCC);
    RegisterMember(L"ProductName", &aF4);
    RegisterMember(L"ProductIcon", &a11C);
    RegisterMember(L"ProductDescription", &a144);
    RegisterMember(L"ProductAbilityID", &a16C);
    RegisterMember(L"HaveAllIngredients", &a17C);

    RecipeResRefStorage ref(product);
    ItemTemplate::ReadDisplay(&ref.value, aF4.GetAddress_0xC(), a11C.GetAddress_0xC(),
                              a144.GetAddress_0xC(), a16C.GetAddress_0xC());
}


