namespace Fesl {
class FeslUnknown_00437910 {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
    virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2C();
    virtual void vf30(); virtual void vf34(); virtual void vf38(); virtual void vf3C();
    virtual void vf40(); virtual void vf44(); virtual void vf48(); virtual void vf4C();
    virtual void vf50(); virtual void vf54(); virtual void vf58(); virtual void vf5C();
    virtual void vf60(int a, int b, int c);
    virtual void FUN_00437910(int a, int b, int c);
};
}

// Virtual method forwarding to vftable slot 24 (+0x60) on this.
// FUNCTION: 0x00437910
void Fesl::FeslUnknown_00437910::FUN_00437910(int a, int b, int c) {
    vf60(a, b, c);
}
