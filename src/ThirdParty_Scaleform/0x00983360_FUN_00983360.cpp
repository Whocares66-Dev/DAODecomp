struct RefObj { char pad[12]; int refs; void FUN_009802B0(); };
struct State;
void __fastcall FUN_00980BF0(State*);
struct FUN_00980F10Class { bool FUN_00980F10(int); };
struct FUN_0097B320_t { int refs; void ReleasePair(); };
namespace GMemory { void __stdcall Free(void*); }
void __cdecl FUN_00983280(void*);
struct VTable { void* unk0; void (__fastcall *release)(void*, int); };
struct Object { char pad[8]; VTable* table; };
struct Value { unsigned char type; char pad[3]; union { RefObj* ref; Object* obj; FUN_0097B320_t* pair; FUN_00980F10Class state; }; void FUN_00983360(); };
// Releases the value's contents according to its type.
// FUNCTION: 0x00983360
void Value::FUN_00983360() {
 switch (type) {
 case 5: case 11:
  { RefObj* p = ref; if (--p->refs == 0) p->FUN_009802B0(); }
  break;
 case 8: case 12:
  if (state.FUN_00980F10(0)) FUN_00980BF0((State*)&state);
  break;
 case 6:
  if (obj) { FUN_00983280(obj); obj->table->release(obj, 0); obj = 0; }
  break;
 case 7:
  if (pair) { FUN_0097B320_t* p = pair; if (--p->refs <= 0) { p->ReleasePair(); GMemory::Free(p); } pair = 0; }
  break;
 case 9:
  if (obj) { obj->table->release(obj, 0); obj = 0; }
  break;
 }
}
