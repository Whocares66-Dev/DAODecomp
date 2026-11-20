struct Ref;
struct Ops {
    void (__thiscall *add)(Ref*);
    void (__fastcall *release)(Ref*, int);
};
struct Ref { int unk0; int unk4; Ops* unk8; };
struct Source { int* unk0; Ref** unk4; };
typedef struct {
    int unk0;
    Ref* unk4;
    void FUN_00922D40(Source* src);
} Data;
// Copies a value and updates a reference-counted pointer.
// FUNCTION: 0x00922D40
void Data::FUN_00922D40(Source* src)
{
    unk0 = *src->unk0;
    Ref** p = src->unk4;
    if (*p) (*p)->unk8->add(*p);
    if (unk4) unk4->unk8->release(unk4, 0);
    unk4 = *p;
}
