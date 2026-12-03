#include "gfx/GImage.h"

// Copies of the GImage copy constructors emitted by engine code (built with
// exception handling).
// FUNCTION: 0x00407CD0
GImage::GImage(const GImageBase &other) : GImageBase(other)
{
}

// FUNCTION: 0x00407D40 GImage::`vector deleting destructor'

// FUNCTION: 0x00407D90
GImage::GImage(const GImage &other) : GImageBase(other)
{
}
