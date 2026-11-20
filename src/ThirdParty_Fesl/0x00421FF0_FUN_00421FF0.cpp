#include <stdio.h>
class TagFieldOwner { public: int FUN_0041FC40(const char*); };
class FeslEnum { public: void Init(int, const char*, const char*); };
namespace DirtySDK { int TagFieldGetString(int, char*, int, const char*); int TagFieldGetNumber(int, int); }
struct Result { char group[32]; int pos; char name[32]; FeslEnum attribs; };
class FeslIterator { public: TagFieldOwner* owner; int index; bool FUN_00421FF0(Result*); };
__forceinline bool readString(TagFieldOwner* owner, const char* key, char* out) { int v = owner->FUN_0041FC40(key); if (v) { DirtySDK::TagFieldGetString(v, out, 32, ""); return true; } out[0] = 0; return false; }
// Reads the next achievement definition and advances the index.
// FUNCTION: 0x00421FF0
bool FeslIterator::FUN_00421FF0(Result* out) {
 int storage[16]; char* key = (char*)storage;
 sprintf(key, "achiDefs.%d.name", index);
 if (!readString(owner, key, out->name)) return false;
 sprintf(key, "achiDefs.%d.groupName", index);
 readString(owner, key, out->group);
 int value;
 sprintf(key, "achiDefs.%d.pos", index);
 value = owner->FUN_0041FC40(key);
 out->pos = value ? DirtySDK::TagFieldGetNumber(value, -1) : -1;
 sprintf(key, "achiDefs.%d.attribs.{", index);
 out->attribs.Init((int)owner, key, "}");
 ++index;
 return true;
}




