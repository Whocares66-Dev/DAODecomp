#include <string>
#include "ItemLocation.h"
#include "LocString.h"
#include "CResRef.h"
#include "CResGFF.h"
#include "C2DASource.h"
#include "GdaStore.h"
#include "PlaceableStateTable.h"
#include "CRules.h"
#include "CCObject.h"
#include "CCPlaceable.h"
#include "SmartData/Attribute.h"
#include "ResRef.h"  // verified class header (tools/adopt.py)

namespace ECBase { struct ECString { static void __cdecl Format(void*, const wchar_t*, ...); }; }
class CResGFF;


template<class T> __forceinline unsigned char ReadByte(CResGFF* gff,unsigned* h,const char* label,int* ok,T value) { union { T field; unsigned bits; } def; def.field=value; return gff->ReadFieldBYTE(h,label,ok,def.bits); }
template<class T> __forceinline int ReadInt(CResGFF* gff,unsigned* h,const char* label,int* ok,T value) { return gff->ReadFieldINT(h,label,ok,value); }
template<class T> __forceinline unsigned ReadDword(CResGFF* gff,unsigned* h,const char* label,int* ok,T value) { return gff->ReadFieldDWORD(h,label,ok,value); }
template<class T> __forceinline T ReadIntValue(CResGFF* gff,unsigned* h,const char* label,int* ok,const T& value) { return gff->ReadFieldINT(h,label,ok,value); }
extern CRules* g_rules;
// FUNCTION: 0x00750370
int CCPlaceable::ReadFields(CResGFF* gff, unsigned int* gffStruct, unsigned int flags)
{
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
 std::wstring table; data=g_rules->gdaStore->FindTable(0x5d); if(data->ReadString(appearance,0x9a320a51,table) && table.size>0) stateTable=g_rules->unk8->AcquireByName(table);
 if(!walkCount) LoadWalkPatches(gff,h);
 if((flags&9)!=9 && inventory.Get()) { unsigned char saved=interactive; (*inventory.GetAddress_0xC())->LoadItemsFromTemplate(gff,h); interactive=saved; }
 treasureRank=ReadInt(gff,h,"Rank",&ok,treasureRank);
 treasureCategory=ReadInt(gff,h,"TreasureCategory",&ok,treasureCategory);
 roomId1=gff->ReadFieldINT(h,"RoomID1",&ok,roomId1);
 roomId2=gff->ReadFieldINT(h,"RoomID2",&ok,roomId2);
 return 1;
}



