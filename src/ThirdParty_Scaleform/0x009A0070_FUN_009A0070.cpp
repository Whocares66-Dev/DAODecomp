#include "GRefCountBaseImpl.h"
#include <string.h>
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

int** __fastcall FUN_0090F280(int**);

class GFxMovieDefImpl;
class GFxFontManagerStates;

#pragma pack(push, 4)
struct FontData {
    int* shared;
    float scale;
    int mode;
};

#pragma pack(pop)

class GFxFontManager : public GRefCountBaseImpl {
public:
    volatile int unk10;
    GFxMovieDefImpl* volatile unk14;
    int unk18;
    GFxFontManagerStates* unk1C;
    int* unk20;
    FontData data;
    int* unk30;

    GFxFontManager(GFxMovieDefImpl* movie, GFxFontManagerStates* states) throw();
    virtual ~GFxFontManager() throw();
    void FUN_0099FD60();
};

// Initializes the font manager's shared data, default scale and mode, and font resource.
// FUNCTION: 0x009A0070
GFxFontManager::GFxFontManager(GFxMovieDefImpl* movie, GFxFontManagerStates* states) throw()
{
    _ReadWriteBarrier();
    unk10 = 0;
    unk20 = 0;
    FontData* p = &data;
    FUN_0090F280(&p->shared);
    p->scale = 1.0f;
    p->mode = 4;
    memset(&unk30, 0, sizeof(unk30));
    unk14 = movie;
    unk1C = states;
    unk18 = 0;
    FUN_0099FD60();
}
