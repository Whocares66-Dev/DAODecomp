#include <windows.h>
namespace GMemory { void __stdcall Free(void*); }
int __stdcall FUN_0090EE10(int, char*, int);
struct Data { unsigned flags; int unk4; LONG refs; char text[1]; };
class Object {
public:
 Data* data;
 __forceinline Object(const char* s, unsigned n) { FUN_0090F320(s,n); }
 __forceinline Object(const Object& s) throw() : data(s.data) { InterlockedExchangeAdd(&data->refs,1); }
 __forceinline ~Object() throw() { Data* d=data; if (InterlockedExchangeAdd(&d->refs,-1)-1==0) GMemory::Free(d); }
 unsigned FUN_0090EEA0();
 Object* FUN_0090F2A0(const char*);
 void* FUN_0090F320(const char*, unsigned);
 Object* FUN_0090FB90(Object*, unsigned, unsigned);
};
#include <string.h>
namespace GMemory { void* __stdcall Alloc(unsigned); }
extern Data DAT_00C16D9C;
__declspec(noinline) void* Object::FUN_0090F320(const char* str, unsigned len) {
 if (!str) { data=&DAT_00C16D9C; InterlockedExchangeAdd(&DAT_00C16D9C.refs,1); }
 else { data=(Data*)GMemory::Alloc(len+16); memcpy(data->text,str,len); data->text[len]=0; data->refs=1; data->flags=len; data->unk4=len; }
 return this;
}
// Extracts a range into a reference-counted string object.
// FUNCTION: 0x0090FB90
Object* Object::FUN_0090FB90(Object* out, unsigned start, unsigned end) {
 if (end > FUN_0090EEA0()) { out->FUN_0090F2A0(0); return out; }
 if (data->flags & 0x80000000) {
  Object temp(data->text + start, end - start);
  out->Object::Object(temp);
  return out;
 } else {
  int a=FUN_0090EE10(start,data->text,-1);
  int b=FUN_0090EE10(end,data->text,-1);
  Object temp(data->text+a,b-a);
  out->Object::Object(temp);
  return out;
 }
}
