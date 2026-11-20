namespace Physics { class MemoryReadStream { public: void vfunction8(const void*); }; }
class Stub { public: void NoOp_4(const char*); };
extern void* DAT_00AE5758;
struct FeslBuffer { char* begin; char* current; char* end; Physics::MemoryReadStream alloc; void FUN_00433270(const char*, const char*); };
struct FeslObject { char data[64]; FeslObject(const FeslObject*); };
struct Vec { int a,b,c; Physics::MemoryReadStream alloc; void FUN_0043FD80(const Vec*); };
struct Entry { FeslBuffer buffer; FeslObject object; Vec vec; char flag; char pad[3]; };
// Copies a range of Fesl records into uninitialized storage.
// FUNCTION: 0x004409A0
void FUN_004409A0(Entry** out, Entry* first, Entry* last, Entry* dest) {
 *out = dest;
 if (first != last) {
 char* cursor = (char*)first + 0x4c;
 do {
  Entry* p = *out;
  if (p) {
   p->buffer.begin = 0; p->buffer.current = 0; p->buffer.end = 0;
   p->buffer.alloc.vfunction8((cursor - 0x40));
   p->buffer.FUN_00433270(first->buffer.begin, *(char**)(cursor - 0x48));
   p->object.FeslObject::FeslObject((FeslObject*)(cursor - 0x3c));
   FeslObject* obj = &p->object;
   Vec* v = (Vec*)((char*)obj + 64);
   *(void**)obj = &DAT_00AE5758;
   v->a = 0; v->b = 0; v->c = 0;
   v->alloc.vfunction8("EASTL vector");
   ((Stub*)&v->alloc)->NoOp_4("EASTL vector_map");
   *(int*)((char*)obj + 60) = *(int*)((char*)(FeslObject*)(cursor - 0x3c) + 60);
   v->FUN_0043FD80((Vec*)(cursor + 4));
   char c = *(cursor + 0x14); first = (Entry* volatile&)first; *(char*)((char*)v + 16) = c;
  }
  ++*out; ++first; cursor += 100;
 } while (first != last);
 }
}



