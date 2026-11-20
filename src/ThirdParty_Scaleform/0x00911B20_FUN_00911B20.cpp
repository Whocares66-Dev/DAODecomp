#include <new>
class FUN_00917220 { public: char* unk0; unsigned unk4; };
void* __fastcall FUN_00917640(FUN_00917220*, unsigned, unsigned);
template<class T> class GArrayDataBase { public: T* data; unsigned size; unsigned capacity; void Resize(unsigned); };
class GFxRemoveObject2 { public: virtual void f(); int unk4; int unk8; void FUN_0094DAD0(void*, int); GFxRemoveObject2() { unk8 = 0x40000; unk4 = -1; } };
struct Context { char pad0[0x1c]; char log[0xc]; char* allocator; char pad2c[0x2b8]; unsigned index; char pad2e8[4]; GArrayDataBase<GFxRemoveObject2*> arrays[1]; };
void FUN_009105E0(char*, const char*, int);
// Creates and records a RemoveObject2 tag from the input stream.
// FUNCTION: 0x00911B20
void __stdcall FUN_00911B20(Context* ctx, int* input) {
 FUN_00917220* a = (FUN_00917220*)(ctx->allocator + 0x10);
 void* p;
 if (a->unk4 >= 12) { p = a->unk0; a->unk0 += 12; a->unk4 -= 12; } else p = FUN_00917640(a, a->unk4, 12);
 GFxRemoveObject2* obj = p ? new(p) GFxRemoveObject2 : 0;
 obj->FUN_0094DAD0(ctx, *input);
 FUN_009105E0(ctx->log, "  RemoveObject2(%d)\n", obj->unk4);
 GArrayDataBase<GFxRemoveObject2*>* arr = &ctx->arrays[ctx->index];
 unsigned n = arr->size + 1;
 arr->Resize(n);
 arr->data[n-1] = obj;
}


