#include <stdio.h>
class TagFieldOwner { public: int FUN_0041FC40(const char*); __int64 FUN_00424630(const char*, __int64); };
namespace DirtySDK { int TagFieldGetString(int, char*, int, const char*); int TagFieldGetNumber(int,int); }
struct Date { virtual void unk(); virtual void Set(const char*); char pad[8]; };
struct History { __int64 ownerId; int ownerType; char pad0[4]; char name[32]; char groupName[32]; Date date; Date expireDate; int typeId; char pad1[4]; char sourceType[32]; __int64 sourceId; };
__forceinline bool ReadString(TagFieldOwner* owner, const char* key, char* dest) { int field=owner->FUN_0041FC40(key); if (field) { DirtySDK::TagFieldGetString(field,dest,32,""); return true; } *dest=0; return false; }
class FeslHistoryReader { public: TagFieldOwner* owner; int index; bool FUN_00426520(History*); };
// Reads the next history record from tag fields.
// FUNCTION: 0x00426520
bool FeslHistoryReader::FUN_00426520(History* h) {
 struct Buffer { int data[8]; } valueBuf; struct Key { int data[16]; } keyBuf; char* value=(char*)&valueBuf; char* key=(char*)&keyBuf; int field; char* dest;
 sprintf(key,"histories.%d.name",index); if (!ReadString(owner,key,h->name)) return false;
 sprintf(key,"histories.%d.groupName",index); ReadString(owner,key,h->groupName);
 value[0]=0;
 sprintf(key,"histories.%d.date",index); field=owner->FUN_0041FC40(key);
 if (field) DirtySDK::TagFieldGetString(field,value,32,""); else value[0]=0;
 h->date.Set(value);
 sprintf(key,"histories.%d.expireDate",index); field=owner->FUN_0041FC40(key);
 if (field) DirtySDK::TagFieldGetString(field,value,32,""); else value[0]=0;
 h->expireDate.Set(value);
 sprintf(key,"histories.%d.sourceType",index); ReadString(owner,key,h->sourceType);
 sprintf(key,"histories.%d.sourceId",index); h->sourceId=owner->FUN_00424630(key,-1);
 sprintf(key,"histories.%d.ownerType",index); field=owner->FUN_0041FC40(key); h->ownerType=field ? DirtySDK::TagFieldGetNumber(field,0) : 0;
 sprintf(key,"histories.%d.ownerId",index); h->ownerId=owner->FUN_00424630(key,-1);
 sprintf(key,"histories.%d.typeId",index); field=owner->FUN_0041FC40(key); h->typeId=field ? DirtySDK::TagFieldGetNumber(field,0) : 0;
 ++index; return true;
}


