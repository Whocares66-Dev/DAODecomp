struct GRect { float x1, y1, x2, y2; };

struct GMatrix2D {
    GRect EncloseTransform(const GRect& r) const;
};

struct Inner {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual GRect GetBounds();
};

struct GFxGenericCharacter {
    char pad[0x6c];
    Inner* obj;
    GRect FUN_00943B50(const GMatrix2D& m);
};

// FUNCTION: 0x00943B50
GRect GFxGenericCharacter::FUN_00943B50(const GMatrix2D& m)
{
    return m.EncloseTransform(obj->GetBounds());
}
