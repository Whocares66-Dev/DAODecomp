struct InterfaceLayout { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7(); virtual void f8(); virtual unsigned f9(); };
struct Container;
struct Outer;
struct ObjectLayout { char pad0[0x98]; InterfaceLayout* unk98; char pad9c[8]; char unka4[0x10]; unsigned unkb4; char padb8[0x110]; unsigned char unk1c8; };
int __fastcall FUN_00965D30(ObjectLayout*);
void __fastcall FUN_009DAE20(Container*);
void __fastcall FUN_00964E90(Outer*);
// Advances the current index, wrapping and marking entries when it reaches the end.
// FUNCTION: 0x00965D60
void __fastcall FUN_00965D60(ObjectLayout* self) {
    ++self->unkb4;
    unsigned a = FUN_00965D30(self);
    unsigned b = self->unk98->f9();
    if (a < b && self->unkb4 >= a) {
        self->unkb4 = a > 0 ? a - 1 : 0;
    } else if (self->unkb4 >= b) {
        self->unk1c8 |= 2;
        self->unkb4 = 0;
        if (b > 1) {
            FUN_009DAE20((Container*)self->unka4);
            FUN_00964E90((Outer*)self);
        }
    }
}



