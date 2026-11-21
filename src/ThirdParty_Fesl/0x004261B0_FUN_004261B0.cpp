#include <stdio.h>
class TagFieldOwner { public: int FUN_0041FC40(const char*); };
namespace DirtySDK { int TagFieldGetNumber(int, int); int TagFieldGetString(int, char*, int, const char*); }
class FeslDate { public: virtual void f0(); virtual void Set(const char*); };
struct Achievement { char name[32]; unsigned low, high; int valid; int unk2C; int count; FeslDate date; char pad38[8]; char group[32]; };
class FeslIterator { public: TagFieldOwner* owner; int index; bool FUN_004261B0(Achievement*); };
// Reads the next achievement record and advances the iterator.
// FUNCTION: 0x004261B0
bool FeslIterator::FUN_004261B0(Achievement* out) {
 struct Buffer64 { int data[16]; }; struct Buffer32 { int data[8]; }; Buffer64 keybuf, valuebuf; Buffer32 datebuf; char* key = (char*)&keybuf; char* value = (char*)&valuebuf; char* date = (char*)&datebuf;
 sprintf(key, "achievements.%d.ownerId", index);
 union { __int64 id; struct { unsigned low, high; }; } u; u.id = -1;
 int p = owner->FUN_0041FC40(key);
 if (p) { DirtySDK::TagFieldGetString(p, value, 64, ""); sscanf(value, "%I64d", &u.id); }
 if ((u.high & u.low) == 0xffffffff) return false;
 out->high = u.high; out->low = u.low; out->valid = 1;
 sprintf(key, "achievements.%d.count", index);
 p = owner->FUN_0041FC40(key);
 out->count = p ? DirtySDK::TagFieldGetNumber(p, 0) : 0;
 sprintf(key, "achievements.%d.name", index);
 p = owner->FUN_0041FC40(key);
 if (p) DirtySDK::TagFieldGetString(p, out->name, 32, ""); else out->name[0] = 0;
 sprintf(key, "achievements.%d.groupName", index);
 char* group = out->group;
 p = owner->FUN_0041FC40(key);
 if (p) DirtySDK::TagFieldGetString(p, group, 32, ""); else group[0] = 0;
 date[0] = 0;
 sprintf(key, "achievements.%d.date", index);
 p = owner->FUN_0041FC40(key);
 if (p) DirtySDK::TagFieldGetString(p, date, 32, ""); else date[0] = 0;
 out->date.Set(date);
 ++index;
 return true;
}



