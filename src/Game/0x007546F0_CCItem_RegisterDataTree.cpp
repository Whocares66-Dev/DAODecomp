// Compatible stand-ins: CItem.h lacks the literal wstring constructor, while
// SmartData/IAttribute.h includes conflicting full STL declarations.
namespace std {
class wstring {
public:
    int allocator;
    union { int buf[4]; wchar_t* ptr; } data;
    unsigned int length, capacity;
    wstring(const wchar_t*);
    ~wstring();
    wchar_t* text() { return capacity >= 8 ? data.ptr : (wchar_t*)data.buf; }
};
}

class CItem {
public:
   
 virtual ~CItem();
   
 virtual void SetBaseItem(unsigned short);
    char pad4[0x20];
    unsigned short baseItemRow;
    char pad26[0x26];
    std::wstring iconName;

    // Keeping the narrow getter and the int attribute setter reproduces the
    // original's second zero extension after the vtable load.
    __forceinline unsigned short GetBaseItem() { return baseItemRow; }
    unsigned int GetEquippableSlots();
    int* GetInventorySize(int*);
};

#include "CRules.h"
namespace SmartData { class IAttribute { public:

 virtual void* FindMember(unsigned int);
 virtual ~IAttribute();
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
 virtual int GetMemberCount();
 virtual void* CreateMemberIterator();
 virtual void vf48();
 virtual void* GetOwner();
 virtual void RefreshData(); }; }
extern CRules* g_rules;
unsigned int __cdecl Crc32Wide(void*, int);

namespace ECBase { template<class T> struct ECDynArray { int unk0; T* first; T* last; T* end; }; }
struct TlkString { int unk0[10]; };
namespace SmartData {
template<class T> class Attribute : public IAttribute {
public:
   
 virtual void Set(T);
    T Get();
    int unk4, unk8;
    T value;
};
template<> class Attribute<std::wstring> : public IAttribute {
public:
   
 virtual void Set(const std::wstring&);
    int unk4, unk8;
    std::wstring value;
};
}
class CCItem { public:
 char pad0[0x30]; SmartData::IAttribute dataTree;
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
// FUNCTION: 0x007546F0
void CCItem::RegisterDataTree() {
 if (!dataTreeRegistered) {
 dataTreeRegistered = true;
 struct { int x,y; } size; item.GetInventorySize(&size.x);
 SmartData::Attribute<int>* base = &baseItemId;
 base->Set(item.GetBaseItem());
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
            std::wstring name(L"BaseItemID");
            tree = &dataTree;
            unsigned int hash = Crc32Wide(name.text(), name.length);
            tree->AddMember(hash, &baseItemId);
            tree->SetMemberName(&name, hash);
        }
        {
            std::wstring name(L"MaterialType");
            unsigned int hash = Crc32Wide(name.text(), name.length);
            tree->AddMember(hash, &materialType);
            tree->SetMemberName(&name, hash);
        }
        {
            std::wstring name(L"MaterialProgression");
            unsigned int hash = Crc32Wide(name.text(), name.length);
            tree->AddMember(hash, &materialProgression);
            tree->SetMemberName(&name, hash);
        }
        {
            std::wstring name(L"Description");
            unsigned int hash = Crc32Wide(name.text(), name.length);
            tree->AddMember(hash, &description);
            tree->SetMemberName(&name, hash);
        }
        {
            std::wstring name(L"SizeX");
            unsigned int hash = Crc32Wide(name.text(), name.length);
            tree->AddMember(hash, &sizeX);
            tree->SetMemberName(&name, hash);
        }
        {
            std::wstring name(L"SizeY");
            unsigned int hash = Crc32Wide(name.text(), name.length);
            tree->AddMember(hash, &sizeY);
            tree->SetMemberName(&name, hash);
        }
        {
            std::wstring name(L"Icon");
            unsigned int hash = Crc32Wide(name.text(), name.length);
            tree->AddMember(hash, &icon);
            tree->SetMemberName(&name, hash);
        }
        {
            std::wstring name(L"EquippableSlots");
            unsigned int hash = Crc32Wide(name.text(), name.length);
            tree->AddMember(hash, &equippableSlots);
            tree->SetMemberName(&name, hash);
        }
        {
            std::wstring name(L"StackSize");
            unsigned int hash = Crc32Wide(name.text(), name.length);
            tree->AddMember(hash, &stackSize);
            tree->SetMemberName(&name, hash);
        }
        {
            std::wstring name(L"StackingGroupID");
            unsigned int hash = Crc32Wide(name.text(), name.length);
            tree->AddMember(hash, &stackingGroupId);
            tree->SetMemberName(&name, hash);
        }
        {
            std::wstring name(L"AbilityID");
            unsigned int hash = Crc32Wide(name.text(), name.length);
            tree->AddMember(hash, &abilityId);
            tree->SetMemberName(&name, hash);
        }
        {
            std::wstring name(L"Cost");
            unsigned int hash = Crc32Wide(name.text(), name.length);
            tree->AddMember(hash, &cost);
            tree->SetMemberName(&name, hash);
        }
        {
            std::wstring name(L"StoreFlag");
            unsigned int hash = Crc32Wide(name.text(), name.length);
            tree->AddMember(hash, &storeFlag);
            tree->SetMemberName(&name, hash);
        }
        {
            std::wstring name(L"DefaultAmmo");
            unsigned int hash = Crc32Wide(name.text(), name.length);
            tree->AddMember(hash, &defaultAmmo);
            tree->SetMemberName(&name, hash);
        }
        {
            std::wstring name(L"Damaged");
            unsigned int hash = Crc32Wide(name.text(), name.length);
            tree->AddMember(hash, &damaged);
            tree->SetMemberName(&name, hash);
        }
        {
            std::wstring name(L"Unique");
            unsigned int hash = Crc32Wide(name.text(), name.length);
            tree->AddMember(hash, &unique);
            tree->SetMemberName(&name, hash);
        }
        {
            std::wstring name(L"Properties");
            unsigned int hash = Crc32Wide(name.text(), name.length);
            tree->AddMember(hash, &properties);
            tree->SetMemberName(&name, hash);
        }
        {
            std::wstring name(L"PropertyPowers");
            unsigned int hash = Crc32Wide(name.text(), name.length);
            tree->AddMember(hash, &propertyPowers);
            tree->SetMemberName(&name, hash);
        }
        {
            std::wstring name(L"RuneSlots");
            unsigned int hash = Crc32Wide(name.text(), name.length);
            tree->AddMember(hash, &runeSlots);
            tree->SetMemberName(&name, hash);
        }
        {
            std::wstring name(L"RuneSlotMask");
            unsigned int hash = Crc32Wide(name.text(), name.length);
            tree->AddMember(hash, &runeSlotMask);
            tree->SetMemberName(&name, hash);
        }
        {
            std::wstring name(L"NewlyAcquired");
            unsigned int hash = Crc32Wide(name.text(), name.length);
            tree->AddMember(hash, &newlyAcquired);
            tree->SetMemberName(&name, hash);
        }
        {
            std::wstring name(L"Irremovable");
            unsigned int hash = Crc32Wide(name.text(), name.length);
            tree->AddMember(hash, &irremovable);
            tree->SetMemberName(&name, hash);
        }
        {
            std::wstring name(L"Indestructible");
            unsigned int hash = Crc32Wide(name.text(), name.length);
            tree->AddMember(hash, &indestructible);
            tree->SetMemberName(&name, hash);
        }
        {
            std::wstring name(L"InfiniteStock");
            unsigned int hash = Crc32Wide(name.text(), name.length);
            tree->AddMember(hash, &infiniteStock);
            tree->SetMemberName(&name, hash);
        }
        {
            std::wstring name(L"RecipeID");
            unsigned int hash = Crc32Wide(name.text(), name.length);
            tree->AddMember(hash, &recipeId);
            tree->SetMemberName(&name, hash);
        }
 }
 vf64();
}

