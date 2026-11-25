// Supplement CItem.h's ABI-only wstring declaration for literal names. Keep
// the header's storage member (and its bound) and add only nonvirtual methods.
#define pad length() const { return pad[5]; } \
    wchar_t* text() { return static_cast<unsigned int>(pad[6]) >= 8 \
        ? reinterpret_cast<wchar_t*>(pad[1]) : reinterpret_cast<wchar_t*>(&pad[1]); } \
    explicit wstring(const wchar_t*); int pad
#define CITEM_EXTERNAL_TYPES
// Private copies of the string and location types this unit was written against (it still carries private CCObject/CCItem).
namespace std {
class wstring {
public:
    int pad[7];
    wstring();
    ~wstring();
wstring(const wstring& other);
};
}
class ItemLocation {
public:
    int index;
    int group;
    int slot;
    int set;
    int field4;
    int field5;
    static ItemLocation s_invalidLocation;
};
typedef ItemLocation CItemLocationKey;
typedef std::wstring CItemString;
#include "CItem.h"
#undef pad
// No hash containers are used here; the ABI-only string in CItem.h must not
// be mixed with the full STL string pulled in by the unused hash_map include.
#define _HASH_MAP_
#include "SmartData/IAttribute.h"
#include "CRules.h"

typedef std::wstring MemberName;
namespace SmartData {
class AttributeNode : public IAttribute {
public:
 virtual void* FindMember(unsigned int);
 virtual int HasMember(unsigned int);
 virtual void AddMember(unsigned int, void*);
 virtual void RemoveMember(unsigned int);
 virtual unsigned char SetMemberName(void*, unsigned int);
 virtual unsigned int GetMemberId(void*);
 virtual void* GetMemberName(unsigned int);
 virtual void vf20();
 virtual void NotifyObservers();
 virtual void SetFromText(void*);
 virtual void* GetTextInto(void*);
 virtual void* GetText(void*);
 virtual double GetNumber();
 virtual int* GetTypeTag();
 virtual bool SetFromAttribute(void*);
};
}
extern CRules* g_rules;
unsigned int __cdecl Crc32Wide(void*, int);
namespace ECBase { template<class T> struct ECDynArray { int unk0; T* first; T* last; T* end; }; }
struct TlkString { int unk0[10]; };
namespace SmartData {
template<class T> class Attribute : public AttributeNode {
public:
 virtual void Set(T);
 T Get();
 int unk4, unk8;
 T value;
};
template<> class Attribute<std::wstring> : public AttributeNode {
public:
 virtual void Set(const std::wstring&);
 int unk4, unk8;
 std::wstring value;
};
}
class CCItem { public:
 char pad0[0x30]; SmartData::AttributeNode dataTree;
 char pad38[0x440-0x38]; CItem item;
 char pad4a8[0x4bc-0x4a8];
 SmartData::Attribute<ECBase::ECDynArray<unsigned int> > runeSlots;
 SmartData::Attribute<unsigned int> runeSlotMask;
 class ItemLocation* location;
 SmartData::Attribute<int> baseItemId, materialType, materialProgression;
 SmartData::Attribute<TlkString> description;
 SmartData::Attribute<int> sizeX, sizeY;
 SmartData::Attribute<std::wstring> icon;
 SmartData::Attribute<unsigned int> equippableSlots;
 SmartData::Attribute<int> cost;
 int baseCost, invSubgroup;
 SmartData::Attribute<unsigned int> storeFlag;
 SmartData::Attribute<bool> defaultAmmo;
 SmartData::Attribute<int> damaged, stackSize;
 SmartData::Attribute<unsigned int> stackingGroupId;
 SmartData::Attribute<int> unique;
 SmartData::Attribute<bool> newlyAcquired, irremovable, indestructible, infiniteStock;
 SmartData::Attribute<unsigned int> abilityId;
 SmartData::Attribute<int> recipeId;
 SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<int> > > properties, propertyPowers;
 int pad6B8[(0x6e0-0x6b8)/4];
 int baseItemType; int showMaterial; bool dataTreeRegistered;
 virtual void slot00();
 virtual void slot01();
 virtual void slot02();
 virtual void slot03();
 virtual void slot04();
 virtual void slot05();
 virtual void slot06();
 virtual void slot07();
 virtual void slot08();
 virtual void slot09();
 virtual void slot10();
 virtual void slot11();
 virtual void slot12();
 virtual void slot13();
 virtual void slot14();
 virtual void slot15();
 virtual void slot16();
 virtual void slot17();
 virtual void slot18();
 virtual void slot19();
 virtual void slot20();
 virtual void slot21();
 virtual void slot22();
 virtual void slot23();
 virtual void slot24();
 virtual void vf64();
 void RegisterDataTree();
};
__forceinline unsigned short GetBaseItem(const CItem& item) { return item.baseItemRow; }
// FUNCTION: 0x007546F0
void CCItem::RegisterDataTree() {
 if (!dataTreeRegistered) {
 dataTreeRegistered = true;
 struct { int x,y; } size; item.GetInventorySize(&size.x);
 SmartData::Attribute<int>* base = &baseItemId;
 base->Set(GetBaseItem(item));
 sizeX.Set(size.x);
 sizeY.Set(size.y);
 icon.Set(item.iconName);
 equippableSlots.Set(item.GetEquippableSlots());
 int mask=0; g_rules->GetInt(6,base->Get(),0x7af8b426,&mask);
 runeSlotMask.Set(mask);
 baseItemType=0; g_rules->GetInt(6,base->Get(),0x12a02374,&baseItemType);
 showMaterial=0; g_rules->GetInt(6,base->Get(),0x66f63962,&showMaterial);
 SmartData::IAttribute* tree;
 {
 MemberName name(L"BaseItemID");
 tree = &dataTree;
 unsigned int hash = Crc32Wide(name.text(), name.length());
 tree->AddMember(hash, &baseItemId);
 tree->SetMemberName(&name, hash);
 }
#define REGISTER_MEMBER(label, member) { MemberName name(label); unsigned int hash = Crc32Wide(name.text(), name.length()); tree->AddMember(hash, &member); tree->SetMemberName(&name, hash); }
 REGISTER_MEMBER(L"MaterialType", materialType)
 REGISTER_MEMBER(L"MaterialProgression", materialProgression)
 REGISTER_MEMBER(L"Description", description)
 REGISTER_MEMBER(L"SizeX", sizeX)
 REGISTER_MEMBER(L"SizeY", sizeY)
 REGISTER_MEMBER(L"Icon", icon)
 REGISTER_MEMBER(L"EquippableSlots", equippableSlots)
 REGISTER_MEMBER(L"StackSize", stackSize)
 REGISTER_MEMBER(L"StackingGroupID", stackingGroupId)
 REGISTER_MEMBER(L"AbilityID", abilityId)
 REGISTER_MEMBER(L"Cost", cost)
 REGISTER_MEMBER(L"StoreFlag", storeFlag)
 REGISTER_MEMBER(L"DefaultAmmo", defaultAmmo)
 REGISTER_MEMBER(L"Damaged", damaged)
 REGISTER_MEMBER(L"Unique", unique)
 REGISTER_MEMBER(L"Properties", properties)
 REGISTER_MEMBER(L"PropertyPowers", propertyPowers)
 REGISTER_MEMBER(L"RuneSlots", runeSlots)
 REGISTER_MEMBER(L"RuneSlotMask", runeSlotMask)
 REGISTER_MEMBER(L"NewlyAcquired", newlyAcquired)
 REGISTER_MEMBER(L"Irremovable", irremovable)
 REGISTER_MEMBER(L"Indestructible", indestructible)
 REGISTER_MEMBER(L"InfiniteStock", infiniteStock)
 REGISTER_MEMBER(L"RecipeID", recipeId)
#undef REGISTER_MEMBER
 }
 vf64();
}
