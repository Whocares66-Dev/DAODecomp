class GFxResource {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
    virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2C();
    virtual void vf30(); virtual void vf34(); virtual void vf38(); virtual void vf3C();
    virtual void vf40();
};
class GFxConstShapeCharacterDef {
public:
    int pad0[4];
    GFxResource resource;
    void FUN_00910940();
};
// Forwards to the embedded resource's virtual slot 16.
// FUNCTION: 0x00910940
void GFxConstShapeCharacterDef::FUN_00910940()
{
    resource.vf40();
}
