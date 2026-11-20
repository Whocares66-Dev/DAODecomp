class GFxCharacter {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
    virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2C();
    virtual void vf30(); virtual void vf34(); virtual void vf38(); virtual void vf3C();
    virtual unsigned char* vf40();
    unsigned char FUN_0097B1E0();
};

// Returns the byte at offset 0xe4 of the object obtained through virtual slot 0x40.
// FUNCTION: 0x0097B1E0
unsigned char GFxCharacter::FUN_0097B1E0() {
    return vf40()[0xe4];
}
