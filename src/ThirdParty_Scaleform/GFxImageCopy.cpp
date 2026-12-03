#include "gfx/GImage.h"

// Copies of the GImage copy constructors and vector deleting destructor emitted
// by engine code (built with /EHsc at 0x00407CD0..0x00407D90, linked before
// libgfx.lib's non-/EHsc GImage.cpp). Named GFxImageCopy.cpp so it sorts before
// GImage.cpp and its /EHsc GImage::vftable + 0x00407D40 deleting destructor win
// the COMDAT race in default alphabetical link order.
// FUNCTION: 0x00407CD0
GImage::GImage(const GImageBase &other) : GImageBase(other)
{
}

// FUNCTION: 0x00407D40 GImage::`vector deleting destructor'

// FUNCTION: 0x00407D90
GImage::GImage(const GImage &other) : GImageBase(other)
{
}
