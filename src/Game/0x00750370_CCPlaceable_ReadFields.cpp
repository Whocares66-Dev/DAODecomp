#include "ResRef.h"  // verified class header (tools/adopt.py)
namespace std { struct wstring { int pad; char buf[16]; unsigned size, capacity; wstring(); ~wstring(); wstring& operator=(const wstring&); const wchar_t* _Myptr() const { if(capacity>=8) return *(const wchar_t* const*)buf; else return (const wchar_t*)buf; } const wchar_t* c_str() const { const wchar_t* p=*(const wchar_t* const*)buf; if(capacity<8) p=(const wchar_t*)buf; return p; } }; }
namespace ECBase { struct ECString { static void __cdecl Format(void*, const wchar_t*, ...); }; }
class CResGFF;
class ItemLocation { public: void LoadItemsFromTemplate(CResGFF*, unsigned*); };
namespace SmartData { class Attribute { public: int Get(); __declspec(noinline) ItemLocation** GetAddress_0xC() { return (ItemLocation**)(pad+12); } __forceinline void LoadItems(CResGFF* gff,int handle) { (*GetAddress_0xC())->LoadItemsFromTemplate(gff,(unsigned*)handle); } char pad[16]; }; }
struct LocString { unsigned char resolved; int id; std::wstring text; unsigned char tlkFlag, hasText, isLiteral;
 __forceinline LocString& operator=(const LocString& rhs) { resolved=rhs.resolved; id=rhs.id; text=rhs.text; tlkFlag=rhs.tlkFlag; hasText=rhs.hasText; isLiteral=rhs.isLiteral; return *this; }
};

class CResRef : public ResRef { public: ResRef CopyLowered(const ResRef&); };
class CResGFF { public:
 unsigned char ReadFieldBYTE(unsigned int*, const char*, int*, unsigned);
 short ReadFieldSHORT(unsigned int*, const char*, int*, int);
 int ReadFieldINT(unsigned int*, const char*, int*, int);
 unsigned ReadFieldDWORD(unsigned int*, const char*, int*, unsigned);
 std::wstring ReadFieldCExoString(unsigned int*, const char*, int*, const std::wstring&);
 LocString ReadFieldCExoLocString(unsigned int*, const char*, int*, const LocString&);
 ResRef ReadFieldCResRef(unsigned int*, const char*, int*, const ResRef&);
};
template<class T> __forceinline unsigned char ReadByte(CResGFF* gff,unsigned* h,const char* label,int* ok,T value) { union { T field; unsigned bits; } def; def.field=value; return gff->ReadFieldBYTE(h,label,ok,def.bits); }
template<class T> __forceinline int ReadInt(CResGFF* gff,unsigned* h,const char* label,int* ok,T value) { return gff->ReadFieldINT(h,label,ok,value); }
template<class T> __forceinline unsigned ReadDword(CResGFF* gff,unsigned* h,const char* label,int* ok,T value) { return gff->ReadFieldDWORD(h,label,ok,value); }
template<class T> __forceinline T ReadIntValue(CResGFF* gff,unsigned* h,const char* label,int* ok,const T& value) { return gff->ReadFieldINT(h,label,ok,value); }
class C2DASource { public:
 virtual void vf00();
 virtual void vf04();
 virtual void vf08();
 virtual void vf0C();
 virtual void vf10();
 virtual void vf14();
 virtual void vf18();
 virtual void vf1C();
 virtual bool GetStringByRowId(unsigned, unsigned, std::wstring*);
 virtual bool GetFloatByRowId(unsigned, unsigned, float*);
 virtual bool GetIntByRowId(unsigned, unsigned, int*);
 __forceinline bool ReadInt(unsigned short row,unsigned column,int& out) { return GetIntByRowId(row,column,&out); }
 __forceinline bool ReadFloat(unsigned short row,unsigned column,float& out) { return GetFloatByRowId(row,column,&out); }
 __forceinline bool ReadString(unsigned short row,unsigned column,std::wstring& out) { return GetStringByRowId(row,column,&out); }
};
class GdaStore { public: C2DASource* FindTable(unsigned); };
class PlaceableStateTable {};
class PlaceableStateTableCache { public: PlaceableStateTable* Acquire(const std::wstring*); __forceinline PlaceableStateTable* AcquireByName(const std::wstring& name) { return Acquire(&name); } };
class CRules { public: int pad; GdaStore* gdaStore; PlaceableStateTableCache* cache; }; extern CRules* g_rules;
class CCObject { public: virtual void vf000(); int ReadFields(CResGFF*, unsigned int*, unsigned); void SetObjectInteractive(unsigned char); };
class CCPlaceable : public CCObject { public:
 virtual void vf004();
 virtual void vf008();
 virtual void vf00C();
 virtual void vf010();
 virtual void vf014();
 virtual void vf018();
 virtual void vf01C();
 virtual void vf020();
 virtual void vf024();
 virtual void vf028();
 virtual void vf02C();
 virtual void vf030();
 virtual void vf034();
 virtual void vf038();
 virtual void vf03C();
 virtual void vf040();
 virtual void vf044();
 virtual void vf048();
 virtual void vf04C();
 virtual void vf050();
 virtual void vf054();
 virtual void vf058();
 virtual void vf05C();
 virtual void vf060();
 virtual void vf064();
 virtual void vf068();
 virtual void vf06C();
 virtual void SetName(const wchar_t*);
 virtual void vf074();
 virtual void vf078();
 virtual void vf07C();
 virtual void vf080();
 virtual void vf084();
 virtual void vf088();
 virtual void vf08C();
 virtual void vf090();
 virtual void vf094();
 virtual void vf098();
 virtual void vf09C();
 virtual void vf0A0();
 virtual void vf0A4();
 virtual void vf0A8();
 virtual void vf0AC();
 virtual void vf0B0();
 virtual void vf0B4();
 virtual void vf0B8();
 virtual void vf0BC();
 virtual void vf0C0();
 virtual void vf0C4();
 virtual void vf0C8();
 virtual void vf0CC();
 virtual void vf0D0();
 virtual void vf0D4();
 virtual void vf0D8();
 virtual void vf0DC();
 virtual void vf0E0();
 virtual void vf0E4();
 virtual void vf0E8();
 virtual void vf0EC();
 virtual void vf0F0();
 virtual void vf0F4();
 virtual void vf0F8();
 virtual void vf0FC();
 virtual void vf100();
 virtual void vf104();
 virtual void vf108();
 virtual void vf10C();
 virtual void vf110();
 virtual void vf114();
 virtual void vf118();
 virtual void vf11C();
 virtual int GetHealth();
 virtual void SetCurrentHealth(int, int);
 virtual int GetMaxHealth();
 virtual void SetMaxHealth(int);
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
 virtual void ForScript_SetPlot(bool);
 SmartData::Attribute attribute; char pad14[0xb8-0x14]; std::wstring name;
 char padD4[0x42c-0xd4]; unsigned char interactive; char pad42D[0x4f0-0x42d];
 unsigned short appearance; CResRef artMode; char pad533[0x574-0x533]; std::wstring keyName;
 char pad590[0x5b8-0x590]; LocString locPopupText;
 int pickLock, keyRequired, autoRemoveKey; char pad5EC[0x5f8-0x5ec];
 int trapDisarmable, groundPile, isBodyBag; char pad604[0x614-0x604];
 int dieWhenEmpty, cannotAddItems; char pad61C[4]; int isStatic, noObjectId, trapFlag, trapDetectable, trapOneShot;
 char pad634[4]; unsigned char baseType; char pad639[3]; float turnRate; char pad640[4]; int trapDetection, trapDisarm; unsigned char trapType; char pad64D[7]; PlaceableStateTable* stateTable; unsigned short state; char pad65A[6]; unsigned trapCreator, lootableObjectId; char pad668[0x10]; SmartData::Attribute inventory; char pad688[0xc]; int walkCount; char pad698[0x10]; int roomId1, roomId2; char pad6B0[0xc]; int treasureRank, treasureCategory;
 void SetIsBodyBag(int); void LoadWalkPatches(CResGFF*, unsigned*); int ReadFields(CResGFF*, unsigned*, unsigned);
};
// FUNCTION: 0x00750370
int CCPlaceable::ReadFields(CResGFF* gff, unsigned* h, unsigned flags) {
 int ok; CCObject::ReadFields(gff,h,flags);
 std::wstring label; ECBase::ECString::Format(&label,L"(%u)%ls",attribute.Get(),name._Myptr()); SetName(label.c_str());
 autoRemoveKey=ReadByte(gff,h,"AutoRemoveKey",&ok,autoRemoveKey);
 SetCurrentHealth(gff->ReadFieldSHORT(h,"Health",&ok,GetHealth()),1);
 SetMaxHealth(gff->ReadFieldSHORT(h,"MaxHealth",&ok,GetMaxHealth()));
 keyName=gff->ReadFieldCExoString(h,"KeyName",&ok,keyName);
 locPopupText=gff->ReadFieldCExoLocString(h,"LocPopupText",&ok,locPopupText);
 trapDisarmable=ReadByte(gff,h,"TrapDisarmable",&ok,trapDisarmable);
 trapDetectable=ReadByte(gff,h,"TrapDetectable",&ok,trapDetectable);
 trapDisarm=ReadInt(gff,h,"TrapDisarm",&ok,trapDisarm);
 trapDetection=ReadInt(gff,h,"TrapDetection",&ok,trapDetection);
 trapFlag=ReadByte(gff,h,"TrapFlag",&ok,trapFlag);
 trapOneShot=ReadByte(gff,h,"TrapOneShot",&ok,trapOneShot);
 trapType=ReadByte(gff,h,"TrapType",&ok,trapType);
 trapCreator=ReadDword(gff,h,"TrapCreator",&ok,trapCreator);
 SetIsBodyBag(ReadByte(gff,h,"IsBodyBag",&ok,isBodyBag));
 lootableObjectId=ReadDword(gff,h,"LootableObjectId",&ok,lootableObjectId);
 state=ReadIntValue(gff,h,"InitialState",&ok,state);
 SetObjectInteractive(ReadByte(gff,h,"Useable",&ok,interactive)!=0);
 unsigned staticValue=ReadByte(gff,h,"Static",&ok,isStatic); if(noObjectId==1) staticValue=0; isStatic=staticValue; if(staticValue==1) ForScript_SetPlot(true);
 artMode.CopyLowered(gff->ReadFieldCResRef(h,"ArtMode",&ok,ResRef(artMode)));
 appearance=ReadDword(gff,h,"Appearance",&ok,appearance);
 pickLock=ReadInt(gff,h,"PickLock",&ok,pickLock);
 keyRequired=ReadByte(gff,h,"KeyRequired",&ok,keyRequired);
 dieWhenEmpty=ReadByte(gff,h,"DieWhenEmpty",&ok,dieWhenEmpty); if(dieWhenEmpty) cannotAddItems=1;
 ReadByte(gff,h,"GroundPile",&ok,groundPile); groundPile=1;
 int value; C2DASource* data=g_rules->gdaStore->FindTable(0x5d); if(data->ReadInt(appearance,0x5010edc3,value)) baseType=value;
 float rate=0; data=g_rules->gdaStore->FindTable(0x5d); if(data->ReadFloat(appearance,0x5f75a070,rate)) turnRate=rate;
 std::wstring table; data=g_rules->gdaStore->FindTable(0x5d); if(data->ReadString(appearance,0x9a320a51,table) && table.size>0) stateTable=g_rules->cache->AcquireByName(table);
 if(!walkCount) LoadWalkPatches(gff,h);
 if((flags&9)!=9 && inventory.Get()) { unsigned char saved=interactive; (*inventory.GetAddress_0xC())->LoadItemsFromTemplate(gff,h); interactive=saved; }
 treasureRank=ReadInt(gff,h,"Rank",&ok,treasureRank);
 treasureCategory=ReadInt(gff,h,"TreasureCategory",&ok,treasureCategory);
 roomId1=gff->ReadFieldINT(h,"RoomID1",&ok,roomId1);
 roomId2=gff->ReadFieldINT(h,"RoomID2",&ok,roomId2);
 return 1;
}



