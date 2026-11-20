struct GFxData
{
    struct Item { int a, b, c; char d; };
    Item items[5];
    unsigned char flags;
    void FUN_00998690(const GFxData* other);
};
// Copies the fields selected by the source flags.
// FUNCTION: 0x00998690
void GFxData::FUN_00998690(const GFxData* other)
{
    if (other->flags & 1) { flags |= 1; items[0].a = other->items[0].a; items[0].b = other->items[0].b; items[0].c = other->items[0].c; items[0].d = other->items[0].d; }
    if (other->flags & 2) { flags |= 2; items[1].a = other->items[1].a; items[1].b = other->items[1].b; items[1].c = other->items[1].c; items[1].d = other->items[1].d; }
    if (other->flags & 4) { flags |= 4; items[2].a = other->items[2].a; items[2].b = other->items[2].b; items[2].c = other->items[2].c; items[2].d = other->items[2].d; }
    if (other->flags & 8) { flags |= 8; items[3].a = other->items[3].a; items[3].b = other->items[3].b; items[3].c = other->items[3].c; items[3].d = other->items[3].d; }
    if (other->flags & 16) { flags |= 16; items[4].a = other->items[4].a; items[4].b = other->items[4].b; items[4].c = other->items[4].c; items[4].d = other->items[4].d; }
}


