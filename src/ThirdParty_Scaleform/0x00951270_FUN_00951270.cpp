namespace GMemory { void __stdcall Free(void*); }
struct Ref { int count; char flag; };
struct Obj;
struct Ops { void (__fastcall *first)(Obj*); void (__fastcall *second)(Obj*, int); };
struct Obj { void** vtable; int unk4; Ops* ops; char padC[0x18]; int unk24; };
struct State { char pad[0xab4]; char active; char padAB5[0xf]; Ref* ref; Obj* obj; };
// Processes the active object and releases an expired reference.
// FUNCTION: 0x00951270
void __fastcall FUN_00951270(State* self) {
 if (self->active) {
  if (self->obj && !self->ref->flag) { Ref* r = self->ref; if (r && --r->count == 0) GMemory::Free(r); self->ref = 0; self->obj = 0; }
  Obj* p = self->obj;
  if (p) {
   p->ops->first(p); p->ops->first(p); p->ops->second(p, 0);
   if (p->unk24 && !((char (__thiscall *)(Obj*, int, int))p->vtable[50])(p, 0, 2)) { p->ops->second(p, 0); return; }
   p->ops->second(p, 0);
  }
 }
 self->active = 0;
}
