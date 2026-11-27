// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxMorphCharacter.h"
#include "gfx/GFxConstShapeNoStyles.h"

// Initializes morph shape state and allocates its two endpoint shapes.
// FUNCTION: 0x0095DB60
GFxMorphCharacterDef::GFxMorphCharacterDef()
    : LastRatio(-1.0f), pMesh(0)
{
    pShape1 = new GFxConstShapeNoStyles();
    pShape2 = new GFxConstShapeNoStyles();
}
