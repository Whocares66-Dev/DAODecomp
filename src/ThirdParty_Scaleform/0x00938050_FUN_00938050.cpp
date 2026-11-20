#include <new>
namespace GMemory { void* __stdcall Alloc(unsigned); }
class GRefCountBaseImpl {
public:
 virtual ~GRefCountBaseImpl() throw();
 unsigned unk4, unk8, unkC;
};
struct ActionData { int unk0, unk4, unk8, unkC; char* unk10; unsigned unk14; };
class GASActionBuffer : public GRefCountBaseImpl {
public:
 GASActionBuffer(int* ctx, ActionData* data) throw();
 int pad[6];
};
struct ASContext { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
 virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12();
 virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22();
 virtual char* GetTarget() throw();
 void FUN_00967090(GASActionBuffer*, int); };
struct GASDoInitAction { int unk0; ActionData* unk4; void FUN_00938050(ASContext* ctx); };
// Executes the init action buffer on the given context.
// FUNCTION: 0x00938050
void GASDoInitAction::FUN_00938050(ASContext* ctx) {
 if (unk4 && unk4->unk14 >= 1 && *unk4->unk10) {
   GASActionBuffer* p = (GASActionBuffer*)GMemory::Alloc(0x28);
   if (p) { p->unk4 = 0x56471e89; p->unk8 = 0x9fe1234a; ActionData* d = unk4; char* t = ctx->GetTarget(); p = ::new((void*)p) GASActionBuffer((int*)(t + 0x78), d); } else p = 0;
   ctx->FUN_00967090(p, 2);
   if (p) ((void (__fastcall *)(void*, int))(*(void***)((char*)p + 8))[1])(p, 0);
 }
}
