struct CompareThing { int value; bool operator!=(const CompareThing& other) const; };
struct GASValue {
    unsigned char type;
    unsigned char pad[3];
    CompareThing data;
    bool FUN_00980CF0(const CompareThing& other) const;
    void FUN_00983360();
    void FUN_00980E00(const GASValue* src, unsigned char flags);
    void FUN_00983ED0(const GASValue* src);
};
// FUNCTION: 0x00983ED0
void GASValue::FUN_00983ED0(const GASValue* src) {
    if (type == 8 && !((CompareThing&)data).operator!=(*(const CompareThing*)src)) return;
    FUN_00983360();
    type = 8;
    ((GASValue*)((char*)this + 4))->FUN_00980E00(src, 0);
}
