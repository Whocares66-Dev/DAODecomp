#pragma once
#include "GRefCountBase.h"

struct RefObject;
class GFxMovieDefBindStates : public GRefCountBase<GFxMovieDefBindStates> {
public:
    virtual ~GFxMovieDefBindStates() throw();
    union { void* volatile p0; RefObject* unk10; };
    union { void* volatile p1; RefObject* unk14; };
    union { void* volatile p2; RefObject* unk18; };
    union { void* volatile p3; RefObject* unk1C; };
    union { void* volatile p4; RefObject* unk20; };
    union { void* volatile p5; RefObject* unk24; };
    union { void* volatile p6; RefObject* unk28; };
    union { void* volatile p7; RefObject* unk2C; };
    GFxMovieDefBindStates(void*) throw();
    GFxMovieDefBindStates(const GFxMovieDefBindStates&) throw();
};

