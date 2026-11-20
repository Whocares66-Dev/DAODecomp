struct GFxCharacterData {
    char pad0[0x78];
    char* unk78;
};
class GFxCharacter {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
    virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2C();
    virtual void vf30(); virtual void vf34(); virtual void vf38(); virtual void vf3C();
    virtual void vf40(); virtual void vf44(); virtual void vf48(); virtual void vf4C();
    virtual void vf50(); virtual void vf54(); virtual GFxCharacterData* vf58();
    char* FUN_0097B030();
};
// Returns the field at offset 0x78 of the virtual result, advanced by 0x10.
// FUNCTION: 0x0097B030
char* GFxCharacter::FUN_0097B030() {
    return vf58()->unk78 + 0x10;
}
