class GFxResource {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08(int x);
};

class GFxConstShapeCharacterDef {
public:
    int pad0[4];
    GFxResource unk10;
    void FUN_00910930(int x);
};

// Forwards a call to virtual slot 2 of the subobject at offset 0x10.
// FUNCTION: 0x00910930
void GFxConstShapeCharacterDef::FUN_00910930(int x)
{
    unk10.vf08(x);
}



