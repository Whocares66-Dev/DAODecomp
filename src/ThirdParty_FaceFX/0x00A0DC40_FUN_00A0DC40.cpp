namespace OC3Ent { namespace Face {
struct FxName { int value; FxName(const char*); ~FxName(); };
} }
struct Ref { char pad[12]; int count; };
struct FUN_00A0DC40_Type;
struct Registry { void FUN_00A0E430(FUN_00A0DC40_Type**); };
extern Registry* DAT_00C4BD60;
void FUN_00A0DBC0(OC3Ent::Face::FxName*) throw();
struct FUN_00A0DC40_Type {
 OC3Ent::Face::FxName name;
 short unk4;
 Ref* unk8;
 int unkC, unk10, unk14;
 FUN_00A0DC40_Type(const char*, short, Ref*, int, int);
};
// Constructs a named entry and registers it.
// FUNCTION: 0x00A0DC40
FUN_00A0DC40_Type::FUN_00A0DC40_Type(const char* n, short s, Ref* r, int a, int b) : name(n), unk4(s), unk8(r), unkC(0), unk10(a), unk14(b) {
 { OC3Ent::Face::FxName* temp = (OC3Ent::Face::FxName*)&s; temp->OC3Ent::Face::FxName::FxName(n); FUN_00A0DBC0(temp); temp->~FxName(); }
 if (unk8) ++unk8->count;
 FUN_00A0DC40_Type*& p = *(FUN_00A0DC40_Type**)&s; p = this;
 DAT_00C4BD60->FUN_00A0E430(&p);
}


