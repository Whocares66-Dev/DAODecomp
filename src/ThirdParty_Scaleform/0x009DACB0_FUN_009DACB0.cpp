struct Node
{
    int pad0[2];
    int value;
    int padC[2];
    int count;
};
struct Key
{
    Node *node;
};
struct Item
{
    virtual void f0();
    virtual void f1();
    virtual Key *f2();
};
struct Entry
{
    int unk0;
    Item *item;
};
struct Collection
{
    Entry *entries;
    int count;
};
struct Arg
{
    int unk0;
    unsigned char type;
};
void __fastcall FUN_009808A0(int *self);
// Finds an item whose key matches the supplied key.
// FUNCTION: 0x009DACB0
Item *__fastcall FUN_009DACB0(Collection *self, void *, Arg *arg, Key *key)
{
    if (!key->node->count)
        return 0;
    Item *result = 0;
    int count = self->count;
    if (arg->type > 6)
    {
        for (int i = 0; i < count; ++i)
        {
            Item *item = self->entries[i].item;
            if (item && item->f2()->node == key->node)
            {
                result = item;
                break;
            }
        }
    }
    else
    {
        if (!key->node->value)
            FUN_009808A0((int *)key->node);
        for (int i = 0; i < count; ++i)
        {
            Item *item = self->entries[i].item;
            if (item)
            {
                Key *other = item->f2();
                if (!other->node->value)
                    FUN_009808A0((int *)other->node);
                if (((Node *volatile &)key->node)->value == other->node->value)
                {
                    result = item;
                    break;
                }
            }
        }
    }
    return result;
}
