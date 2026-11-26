
namespace GMemory { void* __stdcall Alloc(unsigned); void __stdcall Free(void*); }
struct Data { int a,b,c,d; };
struct Result { char pad[0x9ca]; char unk9CA; };
struct Object;
struct VTable { void* pad[15]; void (__thiscall *v3c)(Object*); Result* (__thiscall *v40)(Object*); };
struct Object { VTable* vt; char pad4[0x66]; unsigned char unk6A; char pad6B[0x31]; Data* unk9C; };
// Copies or clears a four-word value and updates the associated state.

struct Event { int unk0; int unk4; short unk8; char unkA; char unkB; char unkC; char unkD; };
class GFxButtonCharacter {
public:
    virtual void f00(); virtual void f01(); virtual void f02(); virtual void f03();
    virtual void f04(); virtual void f05(); virtual void f06(); virtual void f07();
    virtual void f08(); virtual void f09(); virtual void f10(); virtual void f11();
    virtual void f12(); virtual void f13(); virtual void f14(); virtual void f15();
    virtual char* f16();
    virtual void f17(); virtual void f18(); virtual void f19(); virtual void f20();
    virtual void f21(); virtual void f22(); virtual void f23(); virtual void f24();
    virtual void f25(); virtual void f26(); virtual void f27(); virtual void f28();
    virtual void f29(); virtual void f30(); virtual void f31(); virtual void f32();
    virtual void f33(); virtual void f34(); virtual void f35(); virtual void f36();
    virtual void f37(); virtual void f38(); virtual void f39(); virtual void f40();
    virtual void f41(); virtual void f42(); virtual void f43(); virtual void f44();
    virtual void f45(); virtual void f46(); virtual void f47(); virtual void f48();
    virtual void f49(); virtual void f50(); virtual void f51(); virtual void f52();
    virtual void f53(); virtual void f54(); virtual void f55(Event*);
    void FUN_00970350();
};
// Dispatches an event when the associated object permits it.

// From src/ThirdParty_Scaleform/0x0096EBF0_FUN_0096EBF0.cpp
// FUNCTION: 0x0096EBF0
void __fastcall FUN_0096EBF0(Object* self, void*, Data* value) {
    Data* old = self->unk9C;
    bool changed = (value != 0) != (old != 0);
    if (!value) {
        GMemory::Free(old);
        self->unk6A &= ~1;
        self->unk9C = value;
    } else {
        if (!old) self->unk9C = (Data*)GMemory::Alloc(16);
        *self->unk9C = *value;
        self->unk6A |= 1;
    }
    self->vt->v40(self)->unk9CA = 1;
    if (changed) self->vt->v3c(self);
}

// From src/ThirdParty_Scaleform/0x00970350_FUN_00970350.cpp
// FUNCTION: 0x00970350
void GFxButtonCharacter::FUN_00970350() {
    char* p = f16();
    if (p && p[0xae6] != 1) {
        Event event;
        event.unk4 = 0;
        event.unk8 = 0;
        event.unkA = 0;
        event.unkC = 0;
        event.unkD = 0;
        event.unk0 = 0x2000;
        event.unkB = -1;
        f55(&event);
    }
}
