struct GFxHolder; struct Log;
struct State { char pad[8]; char* unk08; char pad0c[12]; GFxHolder* holder; int count; char* FUN_00983430(unsigned); };
struct RefThing { int* FUN_00419080(); };
struct RefThingCtor { int FUN_00982CA0(char*); };
struct Value { int FUN_00983120(Log*); };
void __cdecl FUN_009333D0(GFxHolder*, const char*, ...);
void __fastcall FUN_009BFDF0(int*);
namespace GMemory { void __stdcall Free(void*); }
template<class T> struct GArrayDataBase { T* data; unsigned size, capacity; void Resize(unsigned); __forceinline void Append(T value) { unsigned n=size+1; Resize(n); data[n-1]=value; } };
struct Pair { int* ref; RefThing* obj; };
struct ArrayData { Pair* data; unsigned size, capacity; void FUN_00924580(unsigned); __forceinline void Append(int* ref, RefThing* const& obj) {  unsigned n = size + 1; FUN_00924580(n); Pair* p = &data[n-1];
 if (ref) ++*ref;
 int* old = p->ref; if (old && !--*old) GMemory::Free(old);
 p->ref = ref; p->obj = obj;
 } };
struct MouseData { char pad[0x38]; ArrayData refs; GArrayDataBase<void*> listeners; };
// Adds a mouse listener and retains its associated object.
// FUNCTION: 0x009BFF20
void FUN_009BFF20(State* state) {
 if (state->count < 1) { FUN_009333D0(state->holder, "Error: Mouse.addListener needs one argument (the listener object)\n"); return; }
 int a;
 if (*state->FUN_00983430(0) == 6) a = ((Value*)state->FUN_00983430(0))->FUN_00983120((Log*)state->holder); else a = 0;
 RefThing* result = (RefThing*)((RefThingCtor*)state->FUN_00983430(0))->FUN_00982CA0((char*)state->holder);
 RefThing* obj;
 void* listener;
 if (a) { listener = (char*)a + 0x10; obj = (RefThing*)a; } else { listener = result ? (char*)result + 0x6c : 0; obj = result; }
 if (!listener) { FUN_009333D0(state->holder, "Error: Mouse.addListener passed a NULL object; ignored\n"); return; }
 MouseData* mouse = state->unk08 ? (MouseData*)(state->unk08 - 0x10) : 0;
 FUN_009BFDF0((int*)mouse);
 for (unsigned i=0; i<mouse->listeners.size; ++i) if (mouse->listeners.data[i] == listener) return;
 mouse->listeners.Append(listener);
 unsigned n;
 int* ref = obj ? obj->FUN_00419080() : 0;
 mouse->refs.Append(ref, obj);
 if (ref && !--*ref) GMemory::Free(ref);
}
