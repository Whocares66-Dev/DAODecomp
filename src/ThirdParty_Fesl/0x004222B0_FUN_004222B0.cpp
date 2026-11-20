#include <stdio.h>
namespace DirtySDK { int TagFieldGetString(int, char*, int, const char*); int TagFieldGetNumber(int, int); }
class TagFieldOwner { public:
 int FUN_0041FC40(const char*);
 __forceinline bool ReadString(const char* key, char* out, int size) {
  int f = FUN_0041FC40(key);
  if(f) { DirtySDK::TagFieldGetString(f,out,size,""); return true; }
  *out=0; return false;
 }
 __forceinline int ReadNumber(const char* key) {
  int f=FUN_0041FC40(key);
  if(f) return DirtySDK::TagFieldGetNumber(f,0);
  return 0;
 }
};
struct Date { virtual void f(); virtual void set(const char*); };
struct Change { char name[32]; int type; Date date; };
struct State { TagFieldOwner* owner; int index; };
struct Buffer32 { int data[8]; }; struct Buffer64 { int data[16]; };
// Reads the next change's name, type and date from tag fields.
// FUNCTION: 0x004222B0
bool __fastcall FUN_004222B0(State* self, void*, Change* out) {
 Buffer32 d; Buffer64 k; char* date = (char*)&d; char* key = (char*)&k;
 sprintf(key,"changes.%d.name",self->index);
 if(!self->owner->ReadString(key,out->name,32)) return false;
 sprintf(key,"changes.%d.typeId",self->index);
 out->type=self->owner->ReadNumber(key);
 date[0]=0;
 sprintf(key,"changes.%d.date",self->index);
 self->owner->ReadString(key,date,32);
 out->date.set(date);
 ++self->index;
 return true;
}
