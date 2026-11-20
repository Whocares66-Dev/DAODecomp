class GFxConstShapeCharacterDef {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
    virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2C();
    virtual void vf30(); virtual void vf34(); virtual void vf38(); virtual void vf3C();
    virtual void vf40(); virtual void FUN_00945EB0(); virtual void vf48(); virtual void vf4C();
};

// Forward the operation to the embedded polymorphic object.
// FUNCTION: 0x00945EB0
void GFxConstShapeCharacterDef::FUN_00945EB0()
{
    ((GFxConstShapeCharacterDef*)((char*)this + 0x10))->vf4C();
}
