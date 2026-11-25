#include "GFxConstShapeCharacterDef.h"

// Returns the shape's bound (the embedded shape's rectangle at +0x14).
// FUNCTION: 0x00918370
GRectF GFxConstShapeCharacterDef::GetBoundsLocal() const
{
    return GRectF(shape.Bound[0], shape.Bound[1], shape.Bound[2], shape.Bound[3]);
}
