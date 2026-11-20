struct RefThing { int refs; };
struct ValueThing {
    unsigned char type;
    RefThing* value;
    void FUN_00983360();
    void FUN_00983E70(RefThing* p);
};
// FUNCTION: 0x00983E70
void ValueThing::FUN_00983E70(RefThing* p) {
    if (type != 7 || value != p) {
        FUN_00983360();
        type = 7;
        value = p;
        if (p) ++p->refs;
    }
}
