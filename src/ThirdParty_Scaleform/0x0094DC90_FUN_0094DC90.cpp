struct Vec2 { float x, y; };
struct Item { int zero; float x, y; unsigned short unkC; unsigned char unkE; unsigned char unkF; volatile unsigned char kind; };
struct Owner {
    int pad[0x7f8 / 4];
    unsigned flags;
    Item* FUN_0094DB90();
    void FUN_0094DC90(int kind, Vec2* value, unsigned char mode);
};

// FUNCTION: 0x0094DC90
void Owner::FUN_0094DC90(int kind, Vec2* value, unsigned char mode)
{
    if (value->x != 1.1754943508222875e-38f) {
        flags &= ~(1 << (kind));
    }
    Item* item = FUN_0094DB90();
    item->zero = 0;
    item->kind = (unsigned char)kind;
    item->x = value->x;
    item->y = value->y;
    item->unkE = mode;
    item->unkC = 0;
    item->unkF = 0x20;
}
