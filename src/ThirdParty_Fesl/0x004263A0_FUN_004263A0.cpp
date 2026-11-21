#include <stdio.h>
class TagFieldOwner { public: const char* FUN_0041FC40(const char*); };
namespace DirtySDK { int TagFieldGetNumber(const char*, int); void TagFieldGetString(const char*, char*, int, const char*); }
typedef struct { virtual void unused(); virtual void Set(const char*); } DateValue;
typedef struct { char name[32]; unsigned low, high; int valid; int unk2c; int count; DateValue date; } Achievement;
typedef struct { TagFieldOwner* owner; int index; bool FUN_004263A0(Achievement*); } FeslIterator;
// Reads the next achievement's owner, count, name and date.
// FUNCTION: 0x004263A0
bool FeslIterator::FUN_004263A0(Achievement* out) {
 struct Buffer64 { int data[16]; }; struct Buffer32 { int data[8]; }; Buffer64 keybuf, valuebuf; Buffer32 datebuf; char* key = (char*)&keybuf; char* value = (char*)&valuebuf; char* date = (char*)&datebuf;
 sprintf(key, "achievements.%d.ownerId", index);
 unsigned __int64 id = -1;
 const char* field = owner->FUN_0041FC40(key);
 if (field) { DirtySDK::TagFieldGetString(field, value, 64, ""); sscanf(value, "%I64d", &id); }
 if (id == (unsigned __int64)-1) return false;
 out->high = (unsigned)(id >> 32); out->low = (unsigned)id; out->valid = 1;
 sprintf(key, "achievements.%d.count", index);
 field = owner->FUN_0041FC40(key);
 out->count = field ? DirtySDK::TagFieldGetNumber(field, 0) : 0;
 sprintf(key, "achievements.%d.name", index);
 field = owner->FUN_0041FC40(key);
 if (field) DirtySDK::TagFieldGetString(field, out->name, 32, ""); else out->name[0] = 0;
 date[0] = 0;
 sprintf(key, "achievements.%d.date", index);
 field = owner->FUN_0041FC40(key);
 if (field) DirtySDK::TagFieldGetString(field, date, 32, ""); else date[0] = 0;
 out->date.Set(date);
 ++index;
 return true;
}


