// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxMovieClipLoader.h"

// FUNCTION: 0x009AEBB0 GASMovieClipLoader::GetObjectType
#pragma inline_depth(0)
GASObjectInterface::ObjectType EmitGASMovieClipLoaderGetObjectType(const GASMovieClipLoader* p)
{
    return p->GASMovieClipLoader::GetObjectType();
}
#pragma inline_depth()
