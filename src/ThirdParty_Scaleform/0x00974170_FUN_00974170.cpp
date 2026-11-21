struct Entry { int value; int unk4; unsigned layer; int unkC; int arg1; int unk14; int arg2; int arg3; };
struct EntryArray { int unk0; unsigned count; };
struct EntryOwner { EntryArray* entries; int arg0; unsigned count; char padC[16]; int unk1C; };
struct Cursor { EntryOwner* owner; unsigned index;
 __forceinline Cursor(EntryOwner* o) { if (!o->entries) { owner = 0; index = 0; return; } unsigned n = o->entries->count; unsigned i = 0; int* p = (int*)((char*)o->entries + 8); do { if (*p != -2) break; ++i; p += 7; } while (i <= n); owner = o; index = i; }
 __forceinline bool valid() { return owner && owner->entries && index <= owner->entries->count; }
 __forceinline int* get() { return (int*)((char*)owner->entries + index * 28); } void Advance(); };
struct Context { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7(); virtual void f8(); virtual void setup(int); virtual void f10(); virtual void f11(); virtual void f12(); virtual void f13(); virtual void f14(); virtual void f15(); virtual void f16(); virtual void f17(); virtual void f18(); virtual void f19(); virtual void f20(); virtual void f21(); virtual void f22(); virtual void f23(); virtual void f24(); virtual void draw(int,unsigned,int,int,int,int,void*); };
struct ContextHolder { char pad[20]; Context* context; };
struct Item { int pad[2]; EntryOwner* owner; void* parent; };
struct State { int* p; char flag; };
// Draws entries in two passes using the associated rendering context.
// FUNCTION: 0x00974170
void __fastcall FUN_00974170(void* self, void*, Item* item, ContextHolder** holder, int arg3, int arg4) {
 if (item && item->parent == self && item->owner && item->owner->count > 0) {
  EntryOwner* owner = item->owner;
  Context* ctx = (*holder)->context;
  ctx->setup(arg4);
  State state = { &owner->unk1C, 0 };
  for (unsigned pass = 0; pass < 2; ++pass) {
   Cursor cur(owner);
   while (cur.valid()) {
    int* p = cur.get();
    if ((unsigned)p[4] == pass) ctx->draw(owner->arg0, owner->count, p[5], p[7], p[8], arg3, &state);
    cur.Advance();
   }
  }
 }
}

