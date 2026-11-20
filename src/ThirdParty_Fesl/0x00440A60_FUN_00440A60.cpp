// Copy-assigns a range of 100-byte elements (std::copy of an element type), returns the end of the destination.
struct Input;
struct Sub50 {
    char pad[0x10];
    Sub50* FUN_0043FD80(const Sub50* other);
};
struct Owner {
    char pad[0x3c];
    Owner* FUN_0043C190(const Input* other);
};
struct Elem {
    char* first;
    char* last;
    int unk8;
    int unkC;
    Owner owner;       // 0x10
    int unk4C;
    Sub50 sub;         // 0x50
    char flag;         // 0x60
    char pad3[3];

    Elem* FUN_0042A250(char* first, char* last);
};

// FUNCTION: 0x00440A60
Elem* FUN_00440A60(Elem* src, Elem* srcEnd, Elem* dst)
{
    if (src != srcEnd) {
        int* d = &dst->unk4C;
        int* s = &src->unk4C;
        do {
            if (src != dst)
                dst->FUN_0042A250(src->first, (char*)s[-0x12]);
            ((Owner*)(d - 15))->FUN_0043C190((const Input*)(s - 15));
            *d = *s;
            ((Sub50*)(d + 1))->FUN_0043FD80((Sub50*)(s + 1));
            *((char*)(d + 5)) = *((char*)(s + 5));
            ++dst;
            ++src;
            d += 25;
            s += 25;
        } while (src != srcEnd);
    }
    return dst;
}
