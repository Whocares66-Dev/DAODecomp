#include <new>
struct FUN_00917220 { unsigned char* current; unsigned remaining;  };
void* __fastcall FUN_00917640(FUN_00917220*, unsigned, unsigned);
struct GASDoAction { virtual ~GASDoAction(); void* unk4; GASDoAction() : unk4(0) {} void FUN_00937ED0(void*); };
template<class T> struct GArrayDataBase { T* data; unsigned size; unsigned capacity; void Resize(unsigned); };
struct Context { char pad0[0x10]; FUN_00917220 allocator; char pad18[0x74-0x18]; int unk74; };
struct Loader { char pad0[0x1c]; int unk1C[3]; Context* unk28; char pad2C[0x2e4-0x2c]; int unk2E4; char pad2E8[4]; GArrayDataBase<GASDoAction*> unk2EC[3]; void* unk310; };
void __cdecl FUN_009105E0(void*, const char*, int);
void __cdecl FUN_00933CF0(void*, const char*, int);

// Loads an action tag and appends it to the current frame.
// FUNCTION: 0x009380D0
void __stdcall FUN_009380D0(Loader* loader, int* tag) {
 FUN_009105E0(&loader->unk1C, "tag %d: DoActionLoader\n", *tag);
 FUN_00933CF0(&loader->unk1C, "-- actions in frame %d\n", loader->unk28->unk74);
 FUN_00917220* a = &loader->unk28->allocator;
 void* mem;
 if (a->remaining >= 8) { mem = a->current; a->current += 8; a->remaining -= 8; } else mem = FUN_00917640(a, a->remaining, 8);
 GASDoAction* action = mem ? new(mem) GASDoAction : 0;
 void* p = loader->unk310;
 if (!p) p = (char*)loader + 0x30;
 action->FUN_00937ED0(p);
 GArrayDataBase<GASDoAction*>* array = &loader->unk2EC[loader->unk2E4];
 unsigned n = array->size + 1;
 array->Resize(n);
 array->data[n-1] = action;
}


