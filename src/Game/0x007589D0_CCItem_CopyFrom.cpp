// The item ABI uses an out-of-line string assignment. Complete the legacy
// string declaration beside its storage without changing its size.
#define pad : 0; wstring& operator=(const wstring&); int pad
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
// Keep the library typedef distinct from CItem.h's layout declaration.
#define wstring LibraryWString
#include "ECBase/ECString.h"
#undef wstring
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace ItemCopyDetail {
template<class T> struct vector {
 int unk0;
 T* begin;
 T* end;
 T* cap;
 unsigned size();
 struct iterator { vector* container;
 T* ptr;
 iterator(T* p, vector* c) { if(c==0 || c->begin>p || p>c->end) _invalid_parameter_noinfo();
 container=c;
 ptr=p;
 } };
 iterator insert(iterator where, const T& value);
 void _Insert_n(iterator where, unsigned count, const T& value);
 __forceinline unsigned count() const { return begin == 0 ? 0 : end - begin;
 }
 __forceinline unsigned capacity() const { return begin == 0 ? 0 : cap - begin;
 }
 __forceinline T* fill(T* p, unsigned n, T value) {
  for(unsigned i=0;i<n;++i) p[i]=value;
  return p+n;
 }
 __forceinline void push_back(const T& value) {
  if(count() < capacity()) { end=fill(end,1,value);
 }
  else { insert(iterator(end,this),value);
 }
 }
};
}
// Keep the out-of-line insert wrapper visible so the compiler sees that
// its const input is copied before any vector storage can be changed.
template<class T>
__declspec(noinline) typename ItemCopyDetail::vector<T>::iterator ItemCopyDetail::vector<T>::insert(iterator where, const T& value) {
    unsigned offset=count()==0 ? 0 : where.ptr-begin;
    const T savedValue=value;
    _Insert_n(where,1,savedValue);
    return iterator(begin+offset,this);
}
namespace ECBase {
template<class T> struct ECDynArray : ItemCopyDetail::vector<T> {
 static T s_default;
 __forceinline T& checked(unsigned i) { if(!(i<this->count())) _invalid_parameter_noinfo();
 return this->begin[i];
 }
 __forceinline T& at(unsigned i) { if(i<this->count()) return checked(i);
 return s_default;
 }
 void Clear(bool);
 ECDynArray& operator=(const ECDynArray&);
};
}
class Core { public: template<class T> void VectorReserveIfLarger(unsigned);
 };
#include "CGameEffect.h"

class EffectList { public: ECBase::ECDynArray<CGameEffect*>* GetAddress_0x4();
 void AddEffect(CGameEffect*);
 };
class ScriptVarTable { public: int pad[0xd4/4];
 void CopyFrom(void*);
 };
struct TlkString { int data[10];
 };
namespace SmartData {
struct NoMemberLookup;
 struct InternalStorage;
 struct ObserverNotification;
template<class T,class A=NoMemberLookup,class B=InternalStorage,class C=ObserverNotification> struct Attribute {
 virtual void vf00();
 virtual void vf04();
 virtual void vf08();
 virtual void vf0C();
 virtual void vf10();
 virtual void vf14();
 virtual void vf18();
 virtual void vf1C();
 virtual void vf20();
 virtual void vf24();
 virtual void vf28();
 virtual void vf2C();
 virtual void vf30();
 virtual void vf34();
 virtual void vf38();
 virtual void vf3C();
 virtual void vf40();
 virtual void vf44();
 virtual void vf48();
 virtual void vf4C();
 virtual void vf50();
 virtual void Set(unsigned);
 int unk4;
 int observers;
 T value;
 int Get();
 __forceinline void assign(const Attribute& source) { Set(((Attribute&)source).Get());
 }
 __forceinline operator T() { return (T)Get();
 }
 T* GetAddress_0xC();
 __forceinline void copy(const Attribute* p) {
  value=*(p ? &p->value : (const T*)0);
  const char* notification=p ? (const char*)p+4 : 0;
  observers=*(const int*)(notification+4);
 }
};
template<> struct Attribute<TlkString,NoMemberLookup,InternalStorage,ObserverNotification> {
 int pad[0x34/4];
 void* operator=(void*);
};
}
class CCModule { public: int RemoveNamedSlot(std::wstring*, unsigned);
 int SetNamedSlot(std::wstring*, int);
 };
class CClientExoApp { public: CCModule* GetModule();
 };
 extern CClientExoApp* g_clientExoApp;
class ItemContainer { public:
 virtual void vf00();
 virtual void vf04();
 virtual void vf08();
 virtual void vf0C();
 virtual void vf10();
 virtual void vf14();
 virtual void vf18();
 virtual void vf1C();
 virtual void vf20();
 virtual void vf24();
 virtual void RemoveItem(class CCItem*);
};
class CCItem { public:
 virtual void vf00();
 virtual void vf04();
 virtual void vf08();
 virtual void vf0C();
 virtual void vf10();
 virtual void vf14();
 virtual void vf18();
 virtual void vf1C();
 virtual void vf20();
 virtual void vf24();
 virtual void vf28();
 virtual void vf2C();
 virtual void vf30();
 virtual void vf34();
 virtual void vf38();
 virtual void vf3C();
 virtual void vf40();
 virtual void vf44();
 virtual void vf48();
 virtual void vf4C();
 virtual void vf50();
 virtual void vf54();
 virtual void vf58();
 virtual void vf5C();
 virtual void vf60();
 virtual void vf64();
 virtual void vf68();
 virtual void vf6C();
 virtual void vf70();
 virtual void vf74();
 virtual void vf78();
 virtual void vf7C();
 virtual void vf80();
 virtual void vf84();
 virtual void vf88();
 virtual void vf8C();
 virtual void vf90();
 virtual void vf94();
 virtual void vf98();
 virtual void vf9C();
 virtual void vfA0();
 virtual void vfA4();
 virtual void vfA8();
 virtual void vfAC();
 virtual void vfB0();
 virtual void vfB4();
 virtual void vfB8();
 virtual void vfBC();
 virtual void vfC0();
 virtual void vfC4();
 virtual void vfC8();
 virtual void vfCC();
 virtual void vfD0();
 virtual void vfD4();
 virtual void vfD8();
 virtual void vfDC();
 virtual void vfE0();
 virtual void vfE4();
 virtual void vfE8();
 virtual void vfEC();
 virtual void vfF0();
 virtual void vfF4();
 virtual void vfF8();
 virtual void vfFC();
 virtual void vf100();
 virtual void vf104();
 virtual void vf108();
 virtual void vf10C();
 virtual void vf110();
 virtual void vf114();
 virtual void vf118();
 virtual void vf11C();
 virtual void vf120();
 virtual void vf124();
 virtual void vf128();
 virtual void vf12C();
 virtual void vf130();
 virtual void vf134();
 virtual void vf138();
 virtual void vf13C();
 virtual void vf140();
 virtual void vf144();
 virtual void vf148();
 virtual void vf14C();
 virtual void vf150();
 virtual void vf154();
 virtual void vf158();
 virtual void vf15C();
 virtual void vf160();
 virtual void vf164();
 virtual void vf168();
 virtual void vf16C();
 virtual void vf170();
 virtual void vf174();
 virtual void vf178();
 virtual void vf17C();
 virtual void vf180();
 virtual void vf184();
 virtual void vf188();
 virtual void vf18C();
 virtual void vf190();
 virtual void vf194();
 virtual void vf198();
 virtual void vf19C();
 virtual void vf1A0();
 virtual void vf1A4();
 virtual void vf1A8();
 virtual void vf1AC();
 virtual void vf1B0();
 virtual void vf1B4();
 virtual void vf1B8();
 virtual void vf1BC();
 virtual void vf1C0();
 virtual void vf1C4();
 virtual void vf1C8();
 virtual void SetStackSize(int);
 typedef ECBase::ECDynArray<SmartData::Attribute<int> > Properties;
 SmartData::Attribute<int> objectId;
 // +0x4
 char pad14[0xA4];
 std::wstring tagText;
 // +0xB8
 SmartData::Attribute<TlkString> nameAttribute;
 // +0xD4
 char pad108[0x50];
 EffectList* effectList;
 // +0x158
 char pad15C[0x70];
 std::wstring unk1CC;
 // +0x1CC
 std::wstring unk1E8;
 // +0x1E8
 char pad204[0xC0];
 char plot;
 // +0x2C4
 char pad2C5[0x1B];
 ScriptVarTable scriptVariables;
 // +0x2E0
 char pad3B4[0x8C];
 CItem item;
 // +0x440
 int wearerId;
 // +0x4A8
 int unk4AC;
 // +0x4AC
 unsigned char droppable;
 // +0x4B0
 char stealable;
 // +0x4B1
 char pad4B2[0x2];
 int bodyTintMaskOverride;
 // +0x4B4
 int bodyTintOverride;
 // +0x4B8
 char pad4BC[0x2C];
 ItemContainer* location;
 // +0x4E8
 char pad4EC[0x10];
 SmartData::Attribute<int> materialType;
 // +0x4FC
 SmartData::Attribute<int> materialProgression;
 // +0x50C
 SmartData::Attribute<TlkString> description;
 // +0x51C
 char pad550[0x58];
 SmartData::Attribute<int> cost;
 // +0x5A8
 int baseCost;
 // +0x5B8
 int invSubgroup;
 // +0x5BC
 SmartData::Attribute<int> storeFlag;
 // +0x5C0
 char pad5D0[0x10];
 SmartData::Attribute<int> damaged;
 // +0x5E0
 SmartData::Attribute<int> stackSize;
 // +0x5F0
 char pad600[0x10];
 SmartData::Attribute<int> unique;
 // +0x610
 SmartData::Attribute<bool> newlyAcquired;
 // +0x620
 SmartData::Attribute<bool> irremovable;
 // +0x630
 SmartData::Attribute<bool> indestructible;
 // +0x640
 SmartData::Attribute<bool> infiniteStock;
 // +0x650
 SmartData::Attribute<unsigned> abilityId;
 // +0x660
 SmartData::Attribute<int> recipeId;
 // +0x670
 SmartData::Attribute<Properties> properties;
 // +0x680
 SmartData::Attribute<Properties> propertyPowers;
 // +0x69C
 ECBase::ECDynArray<unsigned> propertyEffectIds;
 // +0x6B8
 ECBase::ECDynArray<unsigned> propertyVfxIds;
 // +0x6C8
 int CopyFrom(CCItem*,int);
 void SetMaterialType(int);
 void RegisterDataTree();
 };
// The folded scalar getter reads only the value at +0xC. Its visible body
// preserves the volatile-register information used at the virtual calls.
template<class T,class A,class B,class C>
__declspec(noinline) int SmartData::Attribute<T,A,B,C>::Get() { return (int)value; }
#define FIELD(T, p, o) (*(T*)((char*)(p)+(o)))
// Copy persistent item state, clone valid effects, and reset runtime property IDs.
// FUNCTION: 0x007589D0
int CCItem::CopyFrom(CCItem* src, int flag) {
 if (src == 0) { return 0;
 }
 if (tagText.pad[5]!=0) g_clientExoApp->GetModule()->RemoveNamedSlot(&this->tagText,objectId.Get());
 this->tagText = src->tagText;
 g_clientExoApp->GetModule()->SetNamedSlot(&this->tagText,objectId.Get());
 this->nameAttribute= &src->nameAttribute;
 this->unk1CC = src->unk1CC;
 char plotValue = src->plot;
 this->plot = plotValue;
 if (1==flag) this->scriptVariables.CopyFrom(&src->scriptVariables);
 EffectList* source=src->effectList;
 EffectList* dst=this->effectList;
 if (source && dst) { ECBase::ECDynArray<CGameEffect*>* a=source->GetAddress_0x4();
 for(unsigned i=0;i<((ItemCopyDetail::vector<unsigned>*)a)->size();i++) { CGameEffect* effect=a->at(i);
 if(effect && !effect->invalid) dst->AddEffect(new CGameEffect(*effect));
 } }
 this->unk1E8 = src->unk1E8;
 this->wearerId=-1;
 this->unk4AC=src->unk4AC;
 this->infiniteStock.copy(&src->infiniteStock);
 this->droppable=FIELD(char,src,0x4b0);
 this->stealable=src->stealable;
 this->bodyTintMaskOverride=src->bodyTintMaskOverride;
 this->bodyTintOverride=src->bodyTintOverride;
 this->recipeId.copy(&src->recipeId);
 location=0;
 this->item.SetBaseItem(src->item.baseItemRow);
 SetStackSize(src->stackSize);
 SetMaterialType(src->materialType.Get());
 this->materialProgression.copy(&src->materialProgression);
 this->description= &src->description;
 this->damaged.copy(&src->damaged);
 this->unique.copy(&src->unique);
 this->newlyAcquired.copy(&src->newlyAcquired);
 this->irremovable.copy(&src->irremovable);
 this->indestructible.copy(&src->indestructible);
 this->abilityId.assign(src->abilityId);
 if(this->location) this->location->RemoveItem(this);
 vf64();
 this->cost.copy(&src->cost);
 this->baseCost=src->baseCost;
 this->storeFlag.copy(&src->storeFlag);
 this->invSubgroup=src->invSubgroup;
 typedef ECBase::ECDynArray<SmartData::Attribute<int> > Properties;
 this->properties.copy(&src->properties);
 this->propertyPowers.copy(&src->propertyPowers);
 Properties* properties=this->properties.GetAddress_0xC();
 unsigned n=properties->begin==0 ? 0 : properties->end-properties->begin;
 ECBase::ECDynArray<unsigned>& effects=this->propertyEffectIds;
 effects.Clear(false);
 ECBase::ECDynArray<unsigned>& vfx=this->propertyVfxIds;
 vfx.Clear(false);
 ((Core*)&effects)->VectorReserveIfLarger<unsigned>(n);
 ((Core*)&vfx)->VectorReserveIfLarger<unsigned>(n);
 if(n>0) { const unsigned effectId=-1;
 const unsigned vfxId=-1;
 for(unsigned i=n;i>0;--i) { effects.push_back(effectId);
 vfx.push_back(vfxId);
 } }
 RegisterDataTree();
 return 1;
}
