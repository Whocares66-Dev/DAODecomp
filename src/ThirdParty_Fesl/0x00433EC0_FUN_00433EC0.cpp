struct ListData;
typedef void (*Callback)();
void FUN_004320B0();
void __fastcall FUN_0041F5E0(ListData*);
struct Object { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); };
struct State { char pad0[0x24]; Object* unk24; char pad28[0x4c]; int unk74; int unk78; void FUN_00433B10(int,int,int,const char*); };
struct Manager { char pad[0x48]; int unk48; };
extern Manager* DAT_00C1DA20;
struct Provider { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7(); virtual void f8(); virtual void f9(); virtual void f10(); virtual void f11(); virtual void f12(); virtual void f13(); virtual ListData* f14(); };
extern Provider* DAT_00C1DA08;
void __fastcall FUN_00433210(int*, void*, Callback);
// Handles the active object and unregisters the callback.
// FUNCTION: 0x00433EC0
void __fastcall FUN_00433EC0(State* self) {
    if (self->unk24 && (self->unk74 || self->unk78)) {
        self->FUN_00433B10(0, 0, 5, "");
        Object* obj = self->unk24;
        if (obj) obj->f3();
    }
    ((void (__thiscall *)(int*, Callback))FUN_00433210)(&DAT_00C1DA20->unk48, FUN_004320B0);
    FUN_0041F5E0(DAT_00C1DA08->f14());
}

