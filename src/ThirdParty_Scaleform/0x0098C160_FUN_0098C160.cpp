struct Value
{
    int unk[11];
    Value &FUN_00925AC0(const Value &);
};
struct Obj
{
    int unk[11];
    Obj *CopyFrom(const Obj &);
};
struct Entry
{
    int unk0, unk4, unk8, unkC;
    Value unk10;
    Obj unk3C;
};
struct GFxTextFormat
{
    Entry *unk0;
    unsigned unk4;
    GFxTextFormat(unsigned);
    void FUN_0098C160(const Entry &);
};
// Appends a copy of an entry to the array.
// FUNCTION: 0x0098C160
void GFxTextFormat::FUN_0098C160(const Entry &entry)
{
    unsigned count = unk4 + 1;
    this->GFxTextFormat::GFxTextFormat(count);
    Entry *dst = unk0 + count - 1;
    dst->unk0 = entry.unk0;
    dst->unk4 = entry.unk4;
    dst->unk8 = entry.unk8;
    dst->unkC = entry.unkC;
    dst->unk10.FUN_00925AC0(entry.unk10);
    dst->unk3C.CopyFrom(entry.unk3C);
}
