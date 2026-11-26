#include "gfx/GUnopenedFile.h"

// GUnopenedFile::LTell (and folded LGetLength) returns 0 as SInt64.
GUnopenedFile* Emit_GUnopenedFile()
{
    return new GUnopenedFile();
}

// FUNCTION: 0x0041BA40 GUnopenedFile::LTell
