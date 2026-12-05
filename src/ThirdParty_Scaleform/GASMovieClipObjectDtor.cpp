// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxSprite.h"

struct GASMovieClipObjectDtorEmitter : public GASMovieClipObject
{
    GASMovieClipObjectDtorEmitter(GASStringContext *sc) : GASMovieClipObject(sc)
    {
    }
};

void EmitGASMovieClipObjectDtor(GASStringContext *sc)
{
    GASMovieClipObjectDtorEmitter *obj = new GASMovieClipObjectDtorEmitter(sc);
    delete obj;
}

// FUNCTION: 0x00939E70 GASMovieClipObject::~GASMovieClipObject

// FUNCTION: 0x0093BD70 GASMovieClipObject::`scalar deleting destructor'
