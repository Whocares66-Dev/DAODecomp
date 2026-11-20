struct GASValue {
    void FUN_00980BA0(void* object, unsigned char flags);
    void FUN_00982D40(GASValue* dst, unsigned int flags);
    void FUN_00980E00(const GASValue* src, unsigned char flags);
    GASValue* FUN_00983020(GASValue* dst, unsigned int flags);
};
// FUNCTION: 0x00983020
GASValue* GASValue::FUN_00983020(GASValue* dst, unsigned int flags)
{
    unsigned char type = *(unsigned char*)this;
    if (type != 8 && type != 11) {
        dst->FUN_00980BA0(0, 0);
        return dst;
    }
    if (type == 11) {
        this->FUN_00982D40(dst, flags);
        return dst;
    }
    dst->FUN_00980E00((const GASValue*)((char*)this + 4), 0);
    return dst;
}
