#include "CRules.h"  // verified class header (tools/adopt.py)
namespace std { struct wstring { int allocator; wchar_t buf[8]; unsigned size, capacity; wstring(); wstring(const wchar_t*); ~wstring(); wstring& operator=(const wstring&); unsigned rfind(wchar_t); const wchar_t* data() const { if(capacity>=8) return *(wchar_t* const*)buf; return buf; } const wchar_t* c_str() const {const wchar_t* p=*(wchar_t* const*)buf; if(capacity < 8) p=buf; return p;} }; }
namespace ECBase { struct ECString : std::wstring { ECString() {} ECString(const wchar_t* p):std::wstring(p) {} static void __cdecl Format(void*, const wchar_t*, ...); ECString Left(unsigned); }; template<class T> struct ECDynArray; }
namespace SmartData { class NoMemberLookup; class InternalStorage; class ObserverNotification; template<class T=int,class L=NoMemberLookup,class S=InternalStorage,class N=ObserverNotification> class Attribute { public: virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0c(); virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1c(); virtual void vf20(); virtual void NotifyObservers(); virtual void vf28(); virtual void vf2c(); virtual void vf30(); virtual void vf34(); virtual void vf38(); virtual void vf3c(); virtual void vf40(); virtual void vf44(); virtual void vf48(); virtual void vf4c(); virtual void vf50(); virtual void SetValue(int); __forceinline void Set(int v) {SetValue(v);} int Get(); void* GetAddress_0xC(); int pad[3]; }; }
typedef SmartData::Attribute<> AttrI;
namespace std { template<class T> struct vector { void ReserveIfLarger(unsigned); }; }
namespace ECBase { template<class T> struct ECDynArray:std::vector<T> {void Clear(bool);}; }
class LocString { public: void SetText(const std::wstring&); };
struct TlkString { int unk0, unk4; std::wstring text; int unk24; TlkString(const TlkString&); };
class CResGFF { public: int ReadFieldINT(unsigned*,const char*,int*,int); unsigned char ReadFieldBYTE(unsigned*,const char*,int*,unsigned char); TlkString ReadFieldCExoLocString(unsigned*,const char*,int*,void*); std::wstring ReadFieldCExoString(unsigned*,const char*,int*,const std::wstring&); int GetList(unsigned*,unsigned*,const char*); unsigned GetListCount(unsigned*); int GetListElement(unsigned*,unsigned*,unsigned); };

  extern CRules* g_rules;
class Core { public: int pad[4]; template<class T> void VectorClear(bool); template<class T> void VectorReserveIfLarger(unsigned); };
class CItem { public: virtual ~CItem(); virtual void SetBaseItem(int); void SetVariation(unsigned char); __forceinline int GetTintOverride() const {return tint;} __forceinline void SetTintOverride(int v){tint=v;} __forceinline unsigned char GetVariation() const {return variation;} __forceinline unsigned char GetHeraldry() const {return heraldry;} __forceinline unsigned short GetBaseItem() const { return baseItem; } int pad[8]; unsigned short baseItem; unsigned char variation, pad1; int tint; unsigned char heraldry; int pad30[(0x68-0x30)/4]; };
class CCObject { public: virtual void vf00(); int pad4[(0x440-4)/4]; int ReadFields(CResGFF*,unsigned*,unsigned); };
class CCItem : public CCObject { public: CItem item; unsigned wearerId, unk4ac; unsigned char droppable, stealable; unsigned short unk4b2; int bodyTintMaskOverride,bodyTintOverride; int pad4bc[0x100/4]; int invSubgroup; __forceinline void SetDroppable(bool v){droppable=v;} __forceinline void SetStealable(bool v){stealable=v;} __forceinline int GetInvSubgroup() const {return invSubgroup;} __forceinline void SetInvSubgroup(int v){invSubgroup=v;}
virtual void vf00();
virtual void vf4();
virtual void vf8();
virtual void vfC();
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
virtual void Finish();
virtual void vf68();
virtual void vf6C();
virtual void SetTag(const wchar_t*);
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
virtual void SetLocName(const TlkString&);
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
int ReadFields(CResGFF*,unsigned*,unsigned); void SetDescription(TlkString); void SetMaterialType(int); void SetAbilityId(unsigned); void SetDamaged(int); void SetUnique(int); bool AddProperty(int,int,int,int); void RegisterDataTree(); void RecalculateCost();
};
#define AT(type,off) (*(type*)((char*)this+(off)))
// FUNCTION: 0x007572D0
int CCItem::ReadFields(CResGFF* gff, unsigned* st, unsigned flags) {
 int ok; std::wstring initial(L"<CCItem>");
 SmartData::Attribute<>& name = AT(SmartData::Attribute<>,0xd4);
 ((LocString*)name.GetAddress_0xC())->SetText(initial); name.NotifyObservers();
 CCObject::ReadFields(gff,st,flags);
 item.SetBaseItem(gff->ReadFieldINT(st,"BaseItem",&ok,item.GetBaseItem()));
 SetLocName(gff->ReadFieldCExoLocString(st,"LocalizedName",&ok,name.GetAddress_0xC()));
 SetDescription(gff->ReadFieldCExoLocString(st,"Description",&ok,AT(SmartData::Attribute<>,0x51c).GetAddress_0xC()));
 SetInvSubgroup(gff->ReadFieldINT(st,"InvSubgroup",&ok,GetInvSubgroup()));
 C2DASource* table=g_rules->gdaStore->FindTable(6); if (!table || table->FindRow(item.GetBaseItem())==-1) return 0; else {
 ECBase::ECString tag; ECBase::ECString::Format(&tag,L"(%u)%ls",AT(SmartData::Attribute<>,4).Get(),AT(std::wstring,0xb8).data()); SetTag(tag.c_str());
 int defaultStackSize=AT(SmartData::Attribute<>,0x5f0).Get(); SetStackSize(gff->ReadFieldINT(st,"StackSize",&ok,defaultStackSize));
 item.SetVariation(gff->ReadFieldBYTE(st,"ModelVariation",&ok,item.GetVariation()));
 SetMaterialType(gff->ReadFieldINT(st,"Material",&ok,AT(SmartData::Attribute<>,0x4fc).Get()));
 AT(SmartData::Attribute<>,0x50c).Set(gff->ReadFieldINT(st,"MaterialProgress",&ok,AT(SmartData::Attribute<>,0x50c).Get()));
 item.heraldry=gff->ReadFieldBYTE(st,"Heraldry",&ok,item.GetHeraldry());
 item.SetTintOverride(gff->ReadFieldINT(st,"TintOverride",&ok,item.GetTintOverride()));
 int ability=gff->ReadFieldINT(st,"AbilityID",&ok,AT(SmartData::Attribute<>,0x660).Get()); if(ability<0) ability=200000; SetAbilityId(ability);
 AT(SmartData::Attribute<>,0x670).Set(gff->ReadFieldINT(st,"CraftingRecipeID",&ok,AT(SmartData::Attribute<>,0x670).Get()));
 unsigned entry; int hit=gff->ReadFieldINT(st,"OnHitEffectID",&ok,200000); int power=gff->ReadFieldINT(st,"OnHitPower",&ok,0); unsigned has=hit!=200000 && power>0;
 char list[20]; if(gff->GetList((unsigned*)list,st,"PropertiesList")) {
 SmartData::Attribute<>& pa=AT(SmartData::Attribute<>,0x680); SmartData::Attribute<>& pb=AT(SmartData::Attribute<>,0x69c);
 ECBase::ECDynArray<AttrI>* a=(ECBase::ECDynArray<AttrI>*)pa.GetAddress_0xC(); a->Clear(false); pa.NotifyObservers(); ECBase::ECDynArray<AttrI>* b=(ECBase::ECDynArray<AttrI>*)pb.GetAddress_0xC(); b->Clear(false); pb.NotifyObservers();
 AT(Core,0x6b8).VectorClear<unsigned>(false); AT(Core,0x6c8).VectorClear<unsigned>(false); unsigned count=gff->GetListCount((unsigned*)list)+has; a->ReserveIfLarger(count); b->ReserveIfLarger(count); AT(Core,0x6b8).VectorReserveIfLarger<unsigned>(count); AT(Core,0x6c8).VectorReserveIfLarger<unsigned>(count);
 for(unsigned i=0;i<count;++i) if(gff->GetListElement(&entry,(unsigned*)list,i)) { int id=gff->ReadFieldINT(&entry,"PropertyID",&ok,-1); int p=gff->ReadFieldINT(&entry,"PropertyPower",&ok,-1); if(id!=-1 && p!=-1) AddProperty(id,p,-1,-1); } if(has>0) AddProperty(hit,power,-1,-1);
 }
 std::wstring icon=gff->ReadFieldCExoString(st,"Icon",&ok,ECBase::ECString(L"")); if(icon.size) { icon=((ECBase::ECString&)icon).Left(icon.rfind(L'.')); AT(std::wstring,0x48c)=icon; }
 SetDroppable(gff->ReadFieldBYTE(st,"Droppable",&ok,0)!=0); stealable=gff->ReadFieldBYTE(st,"Stealable",&ok,0)!=0; SetDamaged(gff->ReadFieldBYTE(st,"Damaged",&ok,0)); AT(int,0x5b8)=gff->ReadFieldINT(st,"Cost",&ok,AT(SmartData::Attribute<>,0x5a8).Get()); SetUnique(gff->ReadFieldBYTE(st,"Unique",&ok,0)); bodyTintMaskOverride=gff->ReadFieldINT(st,"BodyTintMask",&ok,bodyTintMaskOverride); bodyTintOverride=gff->ReadFieldINT(st,"BodyTint",&ok,bodyTintOverride); RegisterDataTree(); RecalculateCost(); Finish(); return 1; }
}


