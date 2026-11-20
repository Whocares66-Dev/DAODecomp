struct GRectF { float Left, Top, Right, Bottom; };

struct GFxMorphCharacterDef {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void GetBoundsInto(GRectF* r);
    GRectF* GetBounds(GRectF* r);
};

// FUNCTION: 0x0095DC60
GRectF* GFxMorphCharacterDef::GetBounds(GRectF* r)
{
    GetBoundsInto(r);
    return r;
}
