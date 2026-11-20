struct Dims { char pad[0x24]; unsigned int a; unsigned int b; };
struct Node {
    char pad0[0x10]; Dims* dims; char pad1[0x50]; unsigned char flags;
    __forceinline unsigned char Bit0() const { return flags & 1; }
    __forceinline unsigned char Bit1() const { return (flags >> 1) & 1; }
};
struct Info {
    char pad[0x50]; unsigned char flags;
    __forceinline unsigned char Bit3() const { return (flags >> 3) & 1; }
    __forceinline unsigned char Bit5() const { return (flags >> 5) & 1; }
};
struct Owner { char pad[0x11c]; Node* node; };
struct Obj {
    char pad[0x98];
    Info* info;
    Owner* owner;
    // Returns the larger of two extents of the node, or 0 when it is not usable.
    unsigned int Get();
};

// FUNCTION: 0x0092B220
unsigned int Obj::Get()
{
    Node* n = owner->node;
    unsigned char a = n ? n->Bit0() : info->Bit3();
    if (!a || (n ? n->Bit1() : info->Bit5())) {
        if (n) {
            unsigned int x = n->dims->b;
            unsigned int y = n->dims->a;
            if (x < y)
                return y;
            return x;
        }
    }
    return 0;
}
