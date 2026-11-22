#include "GFxResource.h"  // verified class header (tools/adopt.py)
inline GFxResource::~GFxResource() {}

typedef struct {
    void FUN_00917250();
    int unk0, unk4;
    struct { void *unk0; void (__fastcall *unk4)(void *, int); } *unk8;
} Unk1C;


typedef struct {
    virtual void unk0();
    virtual void unk4();
    virtual void unk8(int);
} Unk10;
struct GFxMovieDataDef : GFxResource {
    char padC[4];
    Unk10 *unk10;
    int unk14;
    int unk18;
    Unk1C *unk1C;
    ~GFxMovieDataDef() throw();
    virtual void vfunction2(void* out);
    virtual int vf08();
};
// Releases the movie data and resource associations.
// FUNCTION: 0x009176A0
GFxMovieDataDef::~GFxMovieDataDef() throw() {
    unk1C->FUN_00917250();
    if (unk1C) unk1C->unk8->unk4(unk1C, 0);
    if (unk10) unk10->unk8(unk14);
}
