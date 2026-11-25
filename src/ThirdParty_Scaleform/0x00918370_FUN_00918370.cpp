#include "GFxConstShapeCharacterDef.h"

// Returns the shape's bound (the embedded shape's rectangle at +0x14).
// FUNCTION: 0x00918370
GRectF GFxConstShapeCharacterDef::GetBoundsLocal() const
{
    return GRectF(shape.rect[0], shape.rect[1], shape.rect[2], shape.rect[3]);
}
