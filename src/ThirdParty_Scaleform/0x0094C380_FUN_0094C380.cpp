#include <windows.h>
class GFxShapeBase {
public:
    virtual ~GFxShapeBase() throw();
    volatile float unk04, unk08, unk0C, unk10;
    volatile int unk14;
    volatile long unk18;
    volatile int unk1C, unk20, unk24, unk28;
    volatile char unk2C, unk2D;
    GFxShapeBase() throw();
};
struct Target {
    int unk0, unk4;
    unsigned short unk8, unkA;
    Target(unsigned short value) throw();
};
class GFxShapeNoStyles : public GFxShapeBase {
public:
    Target data;
    int unk3C, unk40, unk44;
    unsigned short unk48;
    GFxShapeNoStyles(unsigned int value);
};
// FUNCTION: 0x0094C380
GFxShapeNoStyles::GFxShapeNoStyles(unsigned int value) : data((unsigned short)value) {
    unk3C = 0;
    unk40 = 0;
    unk44 = 0;
    unk48 = 0;
}
