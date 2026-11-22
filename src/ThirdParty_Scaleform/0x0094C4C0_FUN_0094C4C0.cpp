#include "GFxResource.h"  // verified class header (tools/adopt.py)
// Embedded shape data, distinct from the resource base.
struct GFxShapeNoStyles
{
    int pad0[4];
    void FUN_0094A830(float value, int arg, float scale);
};

class GFxShapeCharacterDef
{
public:
    char pad0[0x10];
    GFxShapeNoStyles shape;
    void vfunction11(float value, int arg);
};

// FUNCTION: 0x0094C4C0
void GFxShapeCharacterDef::vfunction11(float value, int arg)
{
    shape.FUN_0094A830(value, arg, 100.0f);
}
