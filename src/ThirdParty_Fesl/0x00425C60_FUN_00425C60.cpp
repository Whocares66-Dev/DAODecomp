#include <stdio.h>
class TagFieldOwner { public: int FUN_0041FC40(const char*); __int64 FUN_00424630(const char*, __int64); };
namespace DirtySDK { void __cdecl TagFieldGetString(int, char*, int, const char*); }
struct UserInfo { char name[64]; char unk40[16]; __int64 unk50, unk58, unk60; };
typedef struct { unsigned count; TagFieldOwner* owner; bool FUN_00425C60(unsigned, UserInfo*); } FeslState;
// Reads a user's name, identifiers and namespace from tag fields.
// FUNCTION: 0x00425C60
bool FeslState::FUN_00425C60(unsigned index, UserInfo* out) {
 int buffer[16]; char* key = (char*)buffer;
 if (!out || index >= count) return false;
 sprintf(key,"userInfo.%i.userName",index);
 TagFieldOwner* obj = owner;
 int value = obj->FUN_0041FC40(key);
 if (value) DirtySDK::TagFieldGetString(value,out->name,64,""); else out->name[0]=0;
 sprintf(key,"userInfo.%i.userId",index);
 out->unk50=owner->FUN_00424630(key,0);
 sprintf(key,"userInfo.%i.masterUserId",index);
 obj=owner; out->unk58=obj->FUN_00424630(key,0);
 sprintf(key,"userInfo.%i.xuid",index);
 out->unk60=owner->FUN_00424630(key,0);
 sprintf(key,"userInfo.%i.namespace",index);
 obj=owner;
 char* ns=out->unk40;
 value=obj->FUN_0041FC40(key);
 if (value) DirtySDK::TagFieldGetString(value,ns,16,""); else ns[0]=0;
 return true;
}




