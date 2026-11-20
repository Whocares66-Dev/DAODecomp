#include <windows.h>
class GFxShapeBase {
public:
    virtual ~GFxShapeBase();
    volatile float unk04, unk08, unk0C, unk10;
    volatile int unk14;
    volatile long unk18;
    volatile int unk1C, unk20, unk24, unk28;
    volatile char unk2C, unk2D;
    GFxShapeBase();
};
// Initializes the shape base's reference count, bounds, and state.
// FUNCTION: 0x0094B950
GFxShapeBase::GFxShapeBase() {
    InterlockedExchange(&unk18, 1);
    unk20 = 0x80000000;
    unk24 = 0;
    unk28 = 0;
    unk1C = 0x7fffffff;
    unk04 = 0.0;
    unk08 = 0.0;
    unk0C = 0.0;
    unk10 = 0.0;
    unk2C = 0;
    unk2D = 0;
    unk14 = 0x7fffffff;
}
