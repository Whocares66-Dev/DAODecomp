struct Outer;
struct Listener { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void notify(Outer*, int); };
struct List { Listener** data; int count; };
struct Manager { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7(); virtual void f8(); virtual void f9(); virtual void get(List*, int); };
struct Hooks { void (__thiscall *acquire)(Outer*); void (__fastcall *release)(Outer*, int); };
struct Inner { int pad[0x9ca / 4]; unsigned short pad9c8; unsigned char flag; };
struct Outer { int pad0[2]; Hooks* hooks; int padC[35]; Manager* manager; Inner* inner; };
__declspec(noinline) void __fastcall FUN_00964E90(Outer* self) { self->inner->flag = 1; }
// Notifies listeners in reverse order, then updates the object.
// FUNCTION: 0x00965F20
void __fastcall FUN_00965F20(Outer* self, void*, int arg) {
    if (self) self->hooks->acquire(self);
    List list;
    self->manager->get(&list, arg);
    for (int i = list.count - 1; i >= 0; --i)
        list.data[i]->notify(self, arg);
    FUN_00964E90(self);
    self->hooks->release(self, 0);
}

