namespace registry_type { typedef struct {
 virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void setup(void*, int);
} Type; }
namespace context_type { typedef struct {
 virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0c();
 virtual void vf10(); virtual void vf14(); virtual void vf18();
 virtual void reg(void*, void (*)(), void*);
 int pad[0x33bc/4]; registry_type::Type* registry;
} Type; }
typedef struct { virtual context_type::Type* get(); int unk04, unk08, unk0c; } Object;
extern int PTR_DAT_00bf184c, PTR_DAT_00bf1858, PTR_DAT_00bf1870;
void FUN_00427480(); void FUN_00427490(); void FUN_0042c2c0();
// Registers three callbacks with the context returned by the virtual accessor.
// FUNCTION: 0x0042EB10
void __fastcall FUN_0042EB10(Object* self) {
 context_type::Type* p = self->get();
 p->registry->setup(&self->unk0c, 0);
 p->reg(&PTR_DAT_00bf184c, FUN_00427480, self);
 p->reg(&PTR_DAT_00bf1858, FUN_00427490, self);
 p->reg(&PTR_DAT_00bf1870, FUN_0042c2c0, self);
}
