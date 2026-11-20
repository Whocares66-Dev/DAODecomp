struct Stub { bool IsDwordSet_0x20(); unsigned GetDword_0x20(); };
struct CallbackTarget { virtual void f0(); virtual void f1(int, void*); };
struct Context { char pad0[0x30]; int unk30; char pad34[0x3c]; int* unk70; };
struct State { char pad0[4]; CallbackTarget* target; char pad8[0x10]; char unk18[0x80]; char unk98[0x20]; char unkB8[0x400]; unsigned char unk4B8; };
struct Buffer { int data[298]; };
int FUN_0041E7E0(int,int,int);
void __fastcall FUN_004320C0(Buffer*, void*, char*, char*, char*, unsigned char);
void FUN_00437BA0();
void __fastcall FUN_004380E0(int*, void*, void (*)(), int, int, int);
// Handles an error response or constructs and dispatches a request.
// FUNCTION: 0x00434480
void __fastcall FUN_00434480(State* self, void*, Stub* response, int unused) {
    if (response->IsDwordSet_0x20()) {
        Context* context = (Context*)self->target;
        unsigned code = response->GetDword_0x20();
        if (code == 0xa0 || code == 0xa3) FUN_0041E7E0(0x41434354,0x45525252,code);
        int* p = context->unk70 ? context->unk70 : &context->unk30;
        ((void (__thiscall *)(int*, void (*)(), int, int, int))FUN_004380E0)(p, FUN_00437BA0, code, 0, 0);
    } else {
        Buffer buffer;
        ((void (__thiscall *)(Buffer*, char*, char*, char*, unsigned char))FUN_004320C0)(&buffer, self->unk18, self->unk98, self->unkB8, self->unk4B8);
        self->target->f1(7, &buffer);
    }
}

