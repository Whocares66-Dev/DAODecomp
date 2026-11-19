// Stand-in declarations for VfxObject::SetScale (0x007E9C40)

class VfxSub {
public:
    virtual void u00(); virtual void u04(); virtual void u08(); virtual void u0C();
    virtual void u10(); virtual void u14(); virtual void u18(); virtual void u1C();
    virtual void u20(); virtual void u24(); virtual void u28(); virtual void u2C();
    virtual void u30(); virtual void u34(); virtual void u38(); virtual void u3C();
    virtual void u40(); virtual void u44(); virtual void u48(); virtual void u4C();
    virtual void u50(); virtual void u54(); virtual void u58(); virtual void u5C();
    virtual void u60(); virtual void u64(); virtual void u68(); virtual void u6C();
    virtual void u70(); virtual void u74(); virtual void u78(); virtual void u7C();
    virtual void u80(); virtual void u84(); virtual void u88(); virtual void u8C();
    virtual void u90(); virtual void u94(); virtual void u98(); virtual void u9C();
    virtual void uA0(); virtual void uA4(); virtual void uA8();
    virtual void SetScaleValue(float s);
};

class VfxMid {
public:
    int unk0;
    VfxSub* sub;
};

class VfxTarget {
public:
    char pad0[0x18];
    VfxMid* mid;
};

class VfxTintHolder {
public:
    virtual void u00(); virtual void u04(); virtual void u08(); virtual void u0C();
    virtual void u10(); virtual void u14(); virtual void u18(); virtual void u1C();
    virtual void u20(); virtual void u24(); virtual void u28(); virtual void u2C();
    virtual void u30(); virtual void u34(); virtual void u38(); virtual void u3C();
    virtual void u40(); virtual void u44(); virtual void u48(); virtual void u4C();
    virtual void u50(); virtual void u54(); virtual void u58(); virtual void u5C();
    virtual VfxTarget* GetTarget();
};

class VfxObject {
public:
    char pad0[0x70];
    VfxTintHolder tint;
    void SetScale(float s);
};

// FUNCTION: 0x007E9C40
void VfxObject::SetScale(float s)
{
    VfxTarget* t = tint.GetTarget();
    if (t != 0) {
        VfxSub* sub = t->mid->sub;
        if (sub != 0) {
            sub->SetScaleValue(s);
        }
    }
}
