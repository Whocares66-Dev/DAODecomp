
typedef void (__thiscall *Callback)(void*);

struct Unknown980BD0 {
    int value;
    int unk4;
    unsigned char unk8;
    void FUN_00980BD0(int value, unsigned char flag);
};

struct Object;
struct Dispatch { void* unk0; void (__fastcall *release)(Object*, int); };
struct Object { int unk0; int unk4; Dispatch* unk8; };
struct State { Object* unk0; Object* unk4; unsigned char unk8; };

// Releases the two owned objects and clears their pointers.

struct Interface {
    virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3();
    virtual void f4(); virtual void f5(); virtual void f6();
    virtual void f7(int, int, int);
};
struct Wrapper { Interface* object; int unk04; };
// Forwards arguments and the stored value to the wrapped object's virtual function.

struct GASValue {
    struct { int unk0[2]; struct { void (__thiscall *unk0)(void*); }* unk8; }* unk0;
    void* unk4;
    unsigned char unk8;
    void FUN_00980C80(void*, int);
    void FUN_00980E00(const GASValue*, unsigned char);
};
// Copies the value and conditionally retains its associated objects.

// From src/ThirdParty_Scaleform/0x00980BA0_FUN_00980BA0.cpp
// FUNCTION: 0x00980BA0
void __fastcall FUN_00980BA0(char* state, void*, void* object, unsigned char flags)
{
    state[8] = flags;
    *(void**)state = object;
    if (!(flags & 2) && object)
        (**(Callback**)((char*)object + 8))(object);
    *(int*)(state + 4) = 0;
}

// From src/ThirdParty_Scaleform/0x00980BD0_FUN_00980BD0.cpp
// FUNCTION: 0x00980BD0
void Unknown980BD0::FUN_00980BD0(int value, unsigned char flag)
{
    unk8 = flag;
    this->value = value;
    unk4 = 0;
}

// From src/ThirdParty_Scaleform/0x00980BF0_FUN_00980BF0.cpp
// FUNCTION: 0x00980BF0
void __fastcall FUN_00980BF0(State* state)
{
    if (!(state->unk8 & 2) && state->unk0)
        state->unk0->unk8->release(state->unk0, 0);
    state->unk0 = 0;
    if (!(state->unk8 & 1) && state->unk4)
        state->unk4->unk8->release(state->unk4, 0);
    state->unk4 = 0;
}

// From src/ThirdParty_Scaleform/0x00980CD0_FUN_00980CD0.cpp
// FUNCTION: 0x00980CD0
void __fastcall FUN_00980CD0(Wrapper* self, void*, int a, int b) {
    self->object->f7(a, self->unk04, b);
}

// From src/ThirdParty_Scaleform/0x00980E00_FUN_00980E00.cpp
// FUNCTION: 0x00980E00
void GASValue::FUN_00980E00(const GASValue* src, unsigned char flags) {
    unk8 = flags;
    unk0 = src->unk0;
    if (!(flags & 2) && unk0) unk0->unk8->unk0(unk0);
    unk4 = 0;
    if (src->unk4) FUN_00980C80(src->unk4, src->unk8 & 0xffffff01);
}
