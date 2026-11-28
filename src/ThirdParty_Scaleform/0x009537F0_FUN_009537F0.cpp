struct Ref
{
    int pad[3];
    int count;
};
struct Item;

struct Item
{
    int pad[2];
    void(__thiscall **table)(Item *);
};
struct Tail
{
    void FUN_00980E00(const Tail *, int);
};
struct Object
{
    int unk0;
    Ref *unk4;
    Item *unk8;
    int *unkC;
    Tail unk10;
    Object *FUN_009537F0(const Object *other);
};
// Copies the fields and increments their associated references.
// FUNCTION: 0x009537F0
Object *Object::FUN_009537F0(const Object *other)
{
    unk0 = other->unk0;
    unk4 = other->unk4;
    ++unk4->count;
    Item *item = other->unk8;
    if (item)
        item->table[0](item);
    unk8 = other->unk8;
    int *count = other->unkC;
    if (count)
        ++*count;
    unkC = other->unkC;
    unk10.FUN_00980E00(&other->unk10, 0);
    return this;
}
